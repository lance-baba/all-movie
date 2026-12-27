"""Extract only paired hand sensors, no cameras. Accepts the RevoHuman 2026 MCAP layout."""
import hashlib, json, struct, sys
from pathlib import Path
import numpy as np
from mcap.reader import make_reader
from scipy.spatial.transform import Rotation
from scipy.ndimage import gaussian_filter1d

TOPICS={'joint':'/revohuman/pair/joint_states','fl':'/revohuman/pair/tactile_left',
        'fr':'/revohuman/pair/tactile_right','pl':'/eef/left/pose_world','pr':'/eef/right/pose_world'}

def decode(name,data):
    if data[:2]!=b'\0\1':
        raise ValueError('requires little-endian CDR')
    p=data[4:]
    def size(i):
        return struct.unpack_from('<I',p,i)[0]
    offset=12+size(8)
    def align(n):
        return (offset+n-1)//n*n
    if name.startswith('p'):
        return np.frombuffer(p,'<f8',7,align(8)),None
    offset=align(4)
    n=size(offset)
    offset+=4
    if name.startswith('f'):
        assert n==241
        return np.frombuffer(p,'<f4',n,offset),None
    names=[]
    for i in range(n):
        offset=align(4)
        m=size(offset)
        names.append(bytes(p[offset+4:offset+3+m]).decode('utf8'))
        offset+=4+m
    offset=align(4)
    assert n==size(offset)==42
    offset+=4
    return np.frombuffer(p,'<f8',n,align(8)),names

def read(src,meta):
    with src.open('rb') as fp:
        if hashlib.file_digest(fp,'sha256').hexdigest()!=meta['mcap_sha256']:
            raise ValueError('MCAP hash mismatch')
    channels={k:[] for k in TOPICS}
    topics={v:k for k,v in TOPICS.items()}
    fields=None
    with src.open('rb') as fp:
        for _,c,m in make_reader(fp).iter_messages(topics=topics):
            k=topics[c.topic]
            a,names=decode(k,m.data)
            if names:
                if fields is not None and names!=fields:raise ValueError('channel order changed')
                fields=names
            channels[k].append([m.log_time*1e-9,*a])
    return {k:np.array(v) for k,v in channels.items()},fields

def sampled(arr,t):
    if not (np.diff(arr[:,0])>0).all():raise ValueError('clock')
    pts=[]
    for ch in arr[:,1:].T:
        ok=np.isfinite(ch)
        if ok.mean()<.95:raise ValueError('too many missing measurements')
        pts.append(np.interp(t,arr[ok,0],ch[ok]))
    return np.stack(pts,axis=1)

def twist(pose):
    rot=Rotation.from_quat(pose[:,3:])
    omega=(rot[1:]*rot[:-1].inv()).as_rotvec()
    return np.r_[0,np.cumsum(np.degrees(omega[:,2]))]

def build(folder):
    from scipy.signal import find_peaks
    out=Path(__file__).resolve().parent.parent
    report={}
    for i in (0,1,6):
        stem=folder/f'episode_{i:06}'
        meta=json.loads(stem.with_suffix('.json').read_text())
        assert meta['status']=='Valid' and not meta['needs_review']
        assert meta['task']=='unscrew_bottle_cap_with_both_hands'
        data,fields=read(stem.with_suffix('.mcap'),meta)
        report[i]=dict(task=meta['task'],digest=meta['mcap_sha256'],duration=meta['duration_s'],
            counts={k:len(v) for k,v in data.items()},missing={k:int(np.isnan(v).sum()) for k,v in data.items()},
            annotations=[[r['start_s'],r.get('skill','other'),r.get('hand')] for r in meta['segments']])
    t=np.arange(1,2196)/100
    a={k:sampled(v,t) for k,v in data.items()}
    y=lambda q:gaussian_filter1d(q,7,axis=0)
    curves=np.stack([t,y(a['fl'].sum(1)),y(a['fr'].sum(1)),
        y(a['joint'][:,fields.index('right_index_PIP_joint')]),
        y(a['joint'][:,fields.index('left_index_PIP_joint')]),
        y(a['pl'][:,2]),y(a['pr'][:,2]),
        y(np.linalg.norm(a['pl'][:,:3]-a['pr'][:,:3],axis=1))],axis=1)
    # Common time axis. Only the high-signal portion of the unscrew annotation is used.
    peaks=[]
    for ch in (1,2,3):
        idx=find_peaks(curves[:,ch],distance=51)[0]
        idx=idx[(t[idx]>7.3)&(t[idx]<11.55)]
        if len(idx)!=5:raise ValueError('unexpected grip count')
        peaks.append(idx)
    assert np.max(np.ptp(peaks,axis=0))<30
    report[6]['peaks_seconds']=t[np.array(peaks)].tolist()
    report[6]['column_order']=['time_s','left_tactile_sum_N','right_tactile_sum_N','right_index_PIP_rad',
                              'left_index_PIP_rad','left_palm_z_m','right_palm_z_m','palm_distance_m']
    (out/'research'/'selection.json').write_text(json.dumps(report,indent=2)+'\n')
    np.savez_compressed(out/'paired.npz',trace=curves[549:1700].astype('<f4'),peaks=t[np.array(peaks)])
    print(report[6]['peaks_seconds'])

if __name__=='__main__':
    build(Path(sys.argv[1]))
