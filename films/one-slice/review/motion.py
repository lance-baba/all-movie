"""Check the actual render log. Compare against an independent replay when supplied."""
from pathlib import Path
import os,json
import numpy as np
b=Path(os.environ['B'])
def parse(path,tag):
 return np.array([list(map(float,x.split()[1:])) for x in path.read_text().splitlines() if x.startswith(tag+' ')])
log=b/'all.log'
lens=parse(log,'LENS')
route=parse(log,'ROUTE')
epochs=parse(log,'TIME')
for idx in lens[:,0],route[:,0],epochs[:,1]:
 assert np.array_equal(idx,np.arange(4320))
assert np.isfinite(lens).all() and np.isfinite(route).all()
assert np.array_equal(epochs[:,0],np.full(4320,2))
assert route[:,-1].sum()==0 and route[:,1].min()>.01
if (b/'verify-route.log').exists():
 replay=parse(b/'verify-route.log','ROUTE')
 assert np.max(abs(route-replay))<.00001
eye=lens[:,1:4]; axis=lens[:,4:7]-eye
axis/=np.linalg.norm(axis,axis=1,keepdims=True)
rot=np.degrees(np.arccos(np.clip(np.sum(axis[1:]*axis[:-1],axis=1),-1,1)))
fov=np.degrees(2*np.arctan(lens[:,7]*8/9))
travel=np.linalg.norm(np.diff(eye,axis=0),axis=1)
data=dict(frames_checked_vs_render=len(lens),fps=24,roll_deg=0,distance_m=travel.sum(),max_translation_m_s=travel.max()*24,
 max_pan_tilt_deg_per_frame=rot.max(),max_pan_tilt_deg_s=rot.max()*24,peak_pan_tilt_time_s=float(rot.argmax())/24,
 horizontal_fov_deg=[fov.min(),fov.max()],max_fov_deg_s=abs(np.diff(fov)).max()*24,
 min_radial_m=route[:,1].min(),radial_probe_limit_m=.4,static_segment_crossings=int(route[:,-1].sum()),
 test_scope='Segment between lens centres tested against full geometry at the arrival frame. No swept volumes.',
 peak_helix_extension_m=route[:,4].max(),replayed=(b/'verify-route.log').exists())
assert np.allclose(route[[0,2330,2490,3509],2],[0,1,0,1]) and .28<route[:,4].max()<.3
assert np.allclose(route[[2530,2650],3],[0,1]) and max(rot)<.75
np.savetxt('review/route.csv',np.c_[lens,route[:,1:]],delimiter=',',fmt=['%d']+['%.5f']*9+['%.6f']*4+['%d'],comments='',
 header='frame,x,y,z,target_x,target_y,target_z,frustum_height,focus,iris,clearance_capped_at_40cm,advance,knife,extension,crossing')
Path('review/motion.json').write_text(json.dumps(data,indent=2)+'\n')
print(data)
