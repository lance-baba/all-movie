"""Write editable skin and a separate full static snapshot from the actual renderer."""
import sys, json, gzip, hashlib, struct, subprocess, tempfile
from pathlib import Path
import numpy as np
from audit import inspect, read

def glb(mesh):
    assert len(mesh)%3==0 and np.isfinite(mesh).all()
    pos=mesh[:,:3]
    normal=mesh[:,3:6]
    length=np.linalg.norm(normal,axis=1)
    assert length.min()>1e-6
    normal=normal/length[:,None]
    color=np.full((len(mesh),4),255,dtype='u1')
    color[:,:3]=np.rint(255*np.clip(mesh[:,6:],0,1))
    views,attrs=[],[]
    data=bytearray()
    for a in (pos,normal,color):
        views.append(dict(buffer=0,byteOffset=len(data),byteLength=a.nbytes,target=34962))
        data.extend(a.tobytes())
        attrs.append(dict(bufferView=len(attrs),componentType=5126,count=len(mesh),type='VEC3'))
    attrs[0].update(min=pos.min(0).tolist(),max=pos.max(0).tolist())
    attrs[2].update(componentType=5121,type='VEC4',normalized=True)
    prim=dict(attributes=dict(POSITION=0,NORMAL=1,COLOR_0=2),mode=4,material=0)
    material=dict(doubleSided=True,pbrMetallicRoughness=dict(metallicFactor=0,roughnessFactor=.64))
    doc=dict(asset=dict(version='2.0'),scene=0,scenes=[dict(nodes=[0])],nodes=[dict(mesh=0)],
        buffers=[dict(byteLength=len(data))],meshes=[dict(primitives=[prim])],
        materials=[material],bufferViews=views,accessors=attrs)
    header=json.dumps(doc,separators=(',',':')).encode()
    header+=b' '*(-len(header)%4)
    return struct.pack('<4sIII4s',b'glTF',2,28+len(header)+len(data),len(header),b'JSON')+header+struct.pack('<I4s',len(data),b'BIN\0')+data

def pack(exe,frame,out):
    if not 201<=frame<=244:raise ValueError('outside audited poses')
    out.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run([exe,str(frame),'1'],cwd=tmp,check=True)
        p,q=read(Path(tmp)/'net.bin')
        mesh=np.fromfile(Path(tmp)/'mesh.bin','<f4').reshape(-1,9)
    ids,tri,worst=inspect(p,q)
    assert worst>0
    lines=['# river-dragon skin, +Y up, origin at spineAt(t,0)']
    lines.extend('v %.9g %.9g %.9g'%tuple(v) for v in p[ids])
    prev=-1
    for face,branch in zip(np.searchsorted(ids,q[:,:4])+1,q[:,4]):
        if branch!=prev:
            lines.append('g '+['torso','frontA','frontB','rearA','rearB'][branch])
            prev=branch
        if face[2]==face[3]:face=face[:3]
        lines.append('f '+' '.join(map(str,face)))
    for suffix,body in [('obj',('\n'.join(lines)+'\n').encode()),('glb',glb(mesh))]:
        dest=out/f'river-dragon-{frame}.{suffix}.gz'
        dest.write_bytes(gzip.compress(body,compresslevel=5,mtime=0))
        assert gzip.decompress(dest.read_bytes())==body
        print(dest.name,hashlib.sha256(body).hexdigest())
    print('snapshot triangles',len(mesh)//3)

if __name__=='__main__':
    pack(Path(sys.argv[1]).resolve(),int(sys.argv[2]),Path(sys.argv[3]))
