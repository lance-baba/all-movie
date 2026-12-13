from build import root,base
import json,sys
sys.path.insert(0,str(base))
from bake import extract,rtcore_scene,mesh_construction,normalize
import numpy as np
shots=json.loads((root/'timeline.json').read_text())
report={}
for scene in ('rail','works'):
 data=extract(scene)
 s=rtcore_scene.EmbreeScene()
 mesh=mesh_construction.TriangleMesh(s,data[:,:9].reshape(-1,3,3).copy())
 for c in shots:
  if c['scene']!=scene:continue
  n=24*(c['end']-c['start'])
  x=np.arange(n)[:,None]/n
  a=x*.48+.52*x*x*(3-2*x)
  eye=c['eye']*(1-a)+a*c['move'];aim=c['aim']*(1-a)+a*c['focus']
  t=c['start']+np.arange(n)[:,None]/24
  taps=np.array([.18,.57,1.26,26,26.39,27.08,77.61,78,78.69,87.26,105.51,105.9,106.59,112.13,112.52,113.21,134.4,134.79,135.48,157.1,157.49,158.18])
  tap=(np.exp(-12*np.maximum(t-taps,0))*(t>=taps)).sum(1,keepdims=True)
  strength=.002+c['shake']*.018+tap*.009
  eye[:,1:2]+=strength*np.sin(19*t)
  aim+=np.hstack([np.sin(t*15.1),np.cos(t*23.3),np.cos(t*12.1)])*strength*np.linalg.norm(aim-eye,axis=1,keepdims=True)*.41
  z=normalize(aim-eye);right=normalize(np.cross(z,[0,1,0]));up=np.cross(right,z)
  rays=np.array([normalize(z+(u*right+v*up)*np.tan(c['fov']*np.pi/360)) for u in np.linspace(-2,2,9) for v in np.linspace(-1,1,5)])
  d=rays.transpose(1,0,2).reshape(-1,3).astype('f')
  hit=s.run(np.repeat(eye.astype('f'),45,axis=0),d,output=1)['tfar'].reshape(-1,45)
  axes=s.run(np.repeat(eye.astype('f'),6,axis=0),np.tile(np.vstack([np.eye(3),-np.eye(3)]),(n,1)).astype('f'),output=1)['tfar']
  report[c['id']]=q=dict(frames=n,axis=round(float(axes.min()),4),grid=round(float(hit.min()),4),center=round(float(hit[:,22].min()),4))
  if q['axis']<.13 or q['grid']<.17 or q['center']<.27:print(c['id'],q)
(root/'paths.json').write_text(json.dumps(report,indent=2)+'\n')
