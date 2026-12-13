"""Check the parked car against both islands, the ground and every camera move."""
import struct,gzip,json
from pathlib import Path
import numpy as np
from embreex import mesh_construction,rtcore_scene
from build import root,out,profile
def inspect():
 # The same translation and yaw as engine.js. All checks are in metres.
 code=(root/'engine.js').read_text()
 assert 'vehicle.position.x=.9;vehicle.position.z=.36;vehicle.rotation.y=.24' in code
 raw=gzip.decompress((root.parent/'rain/car.gz').read_bytes())
 o=0;bottom=1;wheels={};faces=[]
 while o<len(raw):
  material,w,n,k=struct.unpack_from('<4i',raw,o);o+=16
  xyz=np.frombuffer(raw,dtype='<i2',count=n*3,offset=o).reshape(-1,3)/10000;o+=n*12
  index=np.frombuffer(raw,dtype='<u4',count=k,offset=o);o+=k*4
  if material in (18,19):
   wheels[w]=min(wheels.get(w,10),xyz[:,1].min());bottom=min(bottom,xyz[:,1].min())
  faces.append(xyz[index].reshape(-1,3,3))
 xyz=np.concatenate(faces)
 c,s=np.cos(.24),np.sin(.24)
 xyz=xyz@np.array([[c,0,-s],[0,1,0],[s,0,c]])+[.9,-bottom,.36]
 # Projected separation along x is a conservative lower bound to the pump bases.
 gaps=[round(float(y-bottom)*1000,3) for y in wheels.values()]
 clearance=float(min(xyz[...,0].min()+1.24,3.35-xyz[...,0].max()))
 assert len(gaps)==4 and max(gaps)<2.5 and clearance>.1
 scene=rtcore_scene.EmbreeScene()
 mesh=mesh_construction.TriangleMesh(scene,xyz.astype('f'))
 near=[]
 for a,b,c,d,fov in profile['rooms']['fuel']['shots']:
  f=(.5-.5*np.cos(np.linspace(0,np.pi,145)))[:,None]
  p=a*(1-f)+b*f;v=(c*(1-f)+d*f)-p
  norm=lambda q:q/np.linalg.norm(q,axis=1,keepdims=True)
  v=norm(v);side=norm(np.cross(v,[0,1,0]));up=np.cross(side,v)
  rays=np.array([norm(v+np.tan(fov*np.pi/360)*(j*side+k*up)) for j in np.linspace(-2,2,33) for k in np.linspace(-1,1,17)])
  dirs=rays.transpose(1,0,2).reshape(-1,3).astype('f')
  result=scene.run(np.repeat(p.astype('f'),561,axis=0),dirs,output=1)
  near.append(round(float(result['tfar'].min()),4))
 assert min(near)>.2
 return dict(triangles=len(xyz),tire_gaps_mm=gaps,base_gap_m=clearance,nearest_hit_m=near)
if __name__=='__main__':
 result=inspect()
 print(result)
 (out/'vehicle.json').write_text(json.dumps(result,indent=2)+'\n')
