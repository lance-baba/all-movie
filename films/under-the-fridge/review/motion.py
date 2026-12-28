import numpy as np, json, os
from pathlib import Path
r=np.loadtxt("review/route.csv",delimiter=",",skiprows=1)
assert r.shape==(1080,18) and (r[:,0]==np.arange(1080)).all()
eye=r[:,1:4]; f=r[:,4:7]-eye
f/=np.linalg.norm(f,axis=1,keepdims=True)
rot=np.degrees(np.arccos(np.clip(np.sum(f[1:]*f[:-1],axis=1),-1,1)))
horiz_fov=np.degrees(2*np.arctan(r[:,7]*8/9))
travel=np.linalg.norm(np.diff(eye,axis=0),axis=1)
data=dict(frames=len(r),fps=24,roll_deg=0,distance_m=travel.sum(),max_translation_m_s=travel.max()*24,
   max_pan_tilt_deg_per_frame=rot.max(),max_pan_tilt_deg_s=rot.max()*24,peak_pan_tilt_time_s=float(rot.argmax())/24,
   horizontal_fov_deg=[horiz_fov.min(),horiz_fov.max()],max_fov_deg_s=abs(np.diff(horiz_fov)).max()*24,
   min_static_radial_m=r[:,10].min(),static_segment_crossings=int(r[:,11].sum()),moving_bbox_lower_bound_m=r[:,12].min(),
   min_dynamic_bbox_frame=int(r[:,12].argmin()),max_grab_speed_mm_s=1000*travel[695:721].max()*24,
   max_grab_pan_tilt_deg_s=rot[695:721].max()*24)
log=Path(os.environ['B'])/'all.log'
if log.exists():
 lens=np.array([list(map(float,x.split()[1:])) for x in log.read_text().splitlines() if x.startswith('LENS ')])
 n=len(lens)
 assert np.max(abs(lens-r[:n,:10]))<.000006
 data["frames_checked_vs_render"]=n
assert not data['static_segment_crossings'] and data['moving_bbox_lower_bound_m']>r[:,9].max()
s=json.dumps(data,indent=2)
print(s)
Path('review/motion.json').write_text(s+'\n')
