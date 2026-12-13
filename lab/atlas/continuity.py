"""Sweep the real view paths against the baking mesh at 24 fps and independently
reconstruct the irradiance sampler from stored coefficients for a calibration check."""
from bake import cfg,extract,normalize,rtcore_scene,mesh_construction,root
from build import out
import numpy as np,json,hashlib
from scipy.ndimage import map_coordinates

def geometry(scene,r):
 data=extract(scene)
 record=json.loads((root/'cache'/f'{scene}.json').read_text())
 assert hashlib.sha256(data.tobytes()).hexdigest()==record['mesh_sha256']
 s=rtcore_scene.EmbreeScene()
 mesh=mesh_construction.TriangleMesh(s,data[:,:9].reshape(-1,3,3).copy())
 result={}
 for tag,(a,b,c,d,fov) in zip(('main','close','reverse'),r['shots']):
  mix=(.5-.5*np.cos(np.linspace(0,np.pi,145)))[:,None]
  eye=a*(1.-mix)+b*mix
  aim=c*(1.-mix)+d*mix
  forward=normalize(aim-eye)
  right=normalize(np.cross(forward,[0,1,0]))
  up=np.cross(right,forward)
  directions=[]
  for x in np.linspace(-1,1,9):
   for y in np.linspace(-1,1,5):
    directions.append(normalize(forward+(2*x*right+y*up)*np.tan(fov*np.pi/360)))
  rays=np.array(directions,np.float32).transpose(1,0,2).reshape(-1,3).copy()
  hits=s.run(np.repeat(eye.astype('f'),45,axis=0),rays,output=1)['tfar'].reshape(145,-1)
  # Account for geometry behind the eye and within the near clip slab.
  starts=np.repeat(eye.astype('f'),6,axis=0)
  axis=np.tile(np.concatenate((np.eye(3),-np.eye(3))),(145,1)).astype('f')
  near=s.run(starts,axis,output=1)['tfar'].reshape(-1,6)
  result[tag]=dict(poses=len(eye),nearest_axis_m=round(float(near.min()),4),nearest_grid_m=round(float(hits.min()),4),center_m=round(float(hits[:,22].min()),4),max_step_m=round(float(np.max(np.linalg.norm(np.diff(eye,axis=0),axis=1))),4))
  assert near.min()>.05 and hits.min()>.09 and hits[:,22].min()>.3, result[tag]
 return result

def check_probe(scene,r,report):
 a=np.fromfile(root/'cache'/f'{scene}.bin','u1').reshape(2,30,6,9,18,3).astype(float)/255
 probe=report['runs']['card-on']['stats']['pos']
 normal_offset=[0,-.13,0]
 x,y,z=(np.array(probe)+normal_offset)/[r[k] for k in ('width','height','length')]+[.5,0,.5]
 coords=np.array([[z*30-.5,y*9-.5,x*18-.5]]).T
 v=np.array([[map_coordinates(a[j,:,3,:,:,c],coords,order=1)[0] for c in range(3)] for j in [0,1]])**2
 errs=[]
 for label,gain in [('card-on',1.),('card-dark',.08)]:
  actual=np.array(report['runs'][label]['stats']['probe'])
  errs.append(float(abs(actual-(v[0]+v[1]*gain)).max()))
 assert max(errs)<.003,errs
 return max(errs)
if __name__=='__main__':
 report={k:geometry(k,r) for k,r in cfg['rooms'].items()}
 (out/'paths.json').write_text(json.dumps(report,indent=2)+'\n')
 print(report)
