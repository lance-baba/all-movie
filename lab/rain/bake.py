"""Extract only exterior geometry from the CC BY CarConcept GLB, no logo textures."""
import gzip,json,struct,sys
from pathlib import Path
import numpy as np
b=Path(sys.argv[1]).read_bytes()
n=struct.unpack_from('<I',b,12)[0];j=json.loads(b[20:20+n]);buf=b[28+n:]
def read(i,k):
 a=j['accessors'][i];v=j['bufferViews'][a['bufferView']]
 tp=np.dtype({5123:'<u2',5125:'<u4',5126:'<f4'}[a['componentType']])
 return np.ndarray((a['count'],k),tp,buf,v.get('byteOffset',0)+a.get('byteOffset',0),(v.get('byteStride',k*tp.itemsize),tp.itemsize))
parts={}
def visit(i,m):
 node=j['nodes'][i]
 from scipy.spatial.transform import Rotation
 transform=np.eye(4);transform[:3,3]=node.get("translation",[0,0,0]);transform[:3,:3]=Rotation.from_quat(node.get("rotation",[0,0,0,1])).as_matrix()@np.diag(node.get("scale",[1]*3))
 m=m@transform
 m=m@np.array(node.get('matrix',np.eye(4))).reshape(4,4).T
 if i in (80,85):m[:3,:3]=Rotation.from_euler("y",30,degrees=True).as_matrix()@m[:3,:3]
 if 'mesh'in node and not node.get('name','').startswith('Interior'):
  for p in j['meshes'][node['mesh']]['primitives']:
   mat=p['material'];a=p['attributes']
   xyz=read(a['POSITION'],3)@m[:3,:3].T+m[:3,3]
   normal=read(a['NORMAL'],3)@np.linalg.inv(m[:3,:3])
   ind=read(p['indices'],1).flatten().astype(int)
   if np.linalg.det(m[:3,:3])<0:ind=ind[::-1]
   if mat in (13,14,18):print(mat,xyz.min(0).round(3),xyz.max(0).round(3))
   parts.setdefault((mat,(i-80)//5 if i>=80 and i<100 and mat!=16 else -1),[]).append((xyz,normal,ind))
 for child in node.get('children',[]):visit(child,m)
visit(0,np.eye(4))
out=bytearray()
for (mat,w),groups in parts.items():
 pos=[];norm=[];idx=[];count=0
 for v,n,ii in groups:
  pos.append(v);norm.append(n);idx.append(ii+count);count+=len(v)
 indices=np.concatenate(idx)
 out+=struct.pack('<4i',mat,w,count,len(indices))
 out+=np.round(np.concatenate(pos)*10000).astype('<i2').tobytes()
 out+=np.round(np.concatenate(norm)*30000).astype('<i2').tobytes()
 out+=indices.astype('<u4').tobytes()
Path('car.gz').write_bytes(gzip.compress(out,mtime=0))
