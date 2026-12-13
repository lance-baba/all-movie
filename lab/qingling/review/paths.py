"""Camera center sweeps, approximate ray clearance and projected prop movement."""
import os,json,subprocess as sp
from pathlib import Path
d=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
lengths=[str(b-a+1) for a,b in cfg['cuts']]
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight','review/path.cpp','-l:libembree4.so.4','-o',d/'path'],check=True)
report={}
for line in sp.check_output([d/'path',*lengths],cwd=d/'6',text=True).splitlines():
 i,n,hits,walk,step,ray,post,motion=line.split()
 rec=report[i]={'frames':int(n),'static_mesh_center_crossings':int(hits),'path_m':float(walk),'max_step_m':float(step),'min_sampled_ray_m':float(ray)}
 if float(post)<999:rec['closest_column_xz_m']=float(post)
 if i in ('3','6'):
  rec['max_cup_rim_offset_px' if i=='3' else 'one_second_tip_step_px']={'1280':float(motion),'390':round(float(motion)*390/1280,3)}
 assert int(hits)==0 and float(post)>0
assert sum(a['frames'] for a in report.values())==cfg['frames']
Path('review/paths.json').write_text(json.dumps(report,indent=2)+'\n')
print(report)
