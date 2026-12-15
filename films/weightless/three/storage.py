"""What can be saved by changing storage only? Measure on actual pose bytes, no re-render."""
from pathlib import Path
import sys,json,gzip
import numpy as np
site=Path(sys.argv[1])
def size(data):return len(gzip.compress(data,compresslevel=5,mtime=0))
out={}
for name in ('alps','dunes','reef'):
    pack=(site/f'{name}.dat').read_bytes()
    raw=gzip.decompress(pack)
    av=int(np.frombuffer(raw,'<u4',8)[5])
    steps=96+8*av
    rest=raw[:-60*steps]
    original=raw[len(rest):]
    headers=np.ndarray((60,24),'<f4',original,0,(steps,4))
    data=np.ndarray((60,av,4),'<u2',original,96,(steps,8,2))
    # Signed position and RGB565 all stay in the 16-bit ring. Reorder high/low bytes.
    def delta(a,axis):
        start=np.take(a,[0],axis=axis)
        return np.concatenate([start,np.diff(a,axis=axis)],axis=axis)
    def encode(d):
        d=delta(delta(d,0),1)
        return d.view('u1').reshape(len(d),av,4,2).transpose(2,3,0,1).tobytes()
    encoded=encode(data)
    rebuilt=np.frombuffer(encoded,'u1').reshape(4,2,60,av).transpose(2,3,0,1).copy().view('<u2').reshape(data.shape)
    for axis in (1,0):rebuilt=np.cumsum(rebuilt,axis=axis,dtype='<u2')
    assert np.array_equal(data,rebuilt)
    # Control positions only in the lossy variant. Store the original camera + hip every frame.
    def project(x):
        q=x*(2.5/32767)+(headers[:,16:19]-headers[:,0:3])[:,None,:]
        dot=lambda k:(q*headers[:,None,k:k+3]).sum(axis=-1)
        z=dot(4)
        assert np.min(z)>0
        return np.stack((dot(8),dot(12)),axis=-1)*(544/headers[:,None,3]/z)[:,:,None]
    xyz=data.view('<i2')[:,:,:3].astype('f8')
    base=project(xyz)
    variants=[]
    for stride in [2,4,8,12]:
        keys=np.unique(np.r_[np.arange(0,60,stride),59])
        r=np.searchsorted(keys,np.arange(60)).clip(1)
        l=keys[r-1];r=keys[r]
        interpolated=xyz[l]+(xyz[r]-xyz[l])*((np.arange(60)-l)/(r-l))[:,None,None]
        err=np.linalg.norm(project(np.floor(interpolated+.5))-base,axis=2)
        omitted=err[np.setdiff1d(np.arange(60),keys)]
        variants.append(dict(stride=stride,keys=len(keys),bytes=size(headers.tobytes()+keys.astype('u1').tobytes()+encode(data[keys])),
            p99px=round(float(np.percentile(omitted,99)),4),maxpx=round(float(err.max()),4)))
    out[name]=dict(vertices=av,packedScene=len(pack),withoutTrack=size(rest),rawTrack=len(original),gzipTrack=size(original),
        reversibleTrack=size(headers.tobytes()+encoded),repackedScene=size(rest+headers.tobytes()+encoded),sparse=variants)
print(json.dumps(out,indent=2))
