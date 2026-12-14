"""Non-imaging camera clearance and global event timing checks."""
from pathlib import Path
import os,json,subprocess as sp,io,hashlib
import numpy as np
d=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
import sys
sys.path.insert(0,str(Path.cwd()))
from shared import prepare,mesh_inputs
prepare(d)
sp.run(['g++','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-Wno-narrowing','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight','review/probe.cpp','-l:libembree4.so.4','-o',d/'probe'],check=True)
paths=zip(cfg['cameras'],cfg['cuts'],strict=True)
job=''.join(f'{i} {a} {b}\n' for i,(a,b) in paths)
arr=np.loadtxt(io.BytesIO(sp.check_output([d/'probe'],input=job.encode(),cwd=d/'7',**mesh_inputs(d))))
frame,ids,t,dist,rain,fog,solar,a,b,flash=arr.T
assert np.array_equal(frame,np.arange(720))
assert np.allclose(t,(frame+.5)/24,rtol=0,atol=2e-6)
assert np.all(np.diff(rain)<=0) and np.all(np.diff(fog)<=0) and np.all(np.diff(solar)>=0)
assert rain[0]==1 and rain[-1]==0 and solar[-1]>.91
def starts(x):return np.flatnonzero(np.diff(np.r_[0,x>.35])>0).tolist()
report={'frames':len(t),'geometry_probes_per_frame':33*17+32*15,'clearance_by_cut':[], 'light_A':starts(a),'light_B':starts(b)}
for i,(first,last) in enumerate(cfg['cuts']):
 j=first+int(np.argmin(dist[first:last+1]))
 report['clearance_by_cut'].append({'cut':i,'closest_probe_m':dist[j],'frame':j})
report['weather']={str(j):{'rain':rain[j],'fog':fog[j],'solar':solar[j]} for j in [0,311,407,432,480,508,551,575,719]}
print(json.dumps(report,indent=1))
assert min(dist)>.085
assert np.array_equal(a[648:],b[648:]) and len(starts(a[:72]))==3 and len(starts(b[216:312]))==3
report['lock']=hashlib.sha256(Path('lock.json').read_bytes()).hexdigest() if Path('lock.json').exists() else None
Path('review/paths.json').write_text(json.dumps(report,indent=2)+'\n')
