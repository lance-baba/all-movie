"""Inspect the 3D ankle controls during single support and the complete sit."""
import json, os, subprocess as sp
from pathlib import Path
import numpy as np

b=Path(os.environ['B'])
sp.run(['g++','-std=c++17','-O1','-ffast-math','-march=native','-fopenmp','-w',
    '-I'+str(b),'-I.','-I'+os.environ['D'],'-I../tile-motion','-I../../lib/cinema',
    '-I../../lab/daylight','review/footfall.cpp','-l:libembree4.so.4','-o',b/'step_check'],check=True)
from io import BytesIO
traces=np.loadtxt(BytesIO(sp.check_output([b/'step_check'])))
results={}
for side,label in [(-1,'right'),(1,'left')]:
    foot=traces[traces[:,1]==side]
    walk=foot[(foot[:,0]>=710)&(foot[:,0]<=772)]
    down=(walk[:,2]>.9999)&(walk[:,3]<1.0)
    stance=down[:-1]&down[1:]
    travel=np.linalg.norm(np.diff(walk[:,4:7],axis=0)[stance],axis=1)
    sit=foot[(foot[:,0]>=791)&(foot[:,0]<=1370)]
    during=np.linalg.norm(sit[:,4:7]-sit[0,4:7],axis=1)
    results[label]={'stance_pairs':int(len(travel)), 'max_ankle_step_in_stance_m':float(travel.max()),
                    'max_ankle_drift_seated_m':float(during.max()),
                    'max_step_height_m':round(float(walk[:,5].max()-.085),5)}
    exit_route=foot[(foot[:,0]>=660)&(foot[:,0]<=708)]
    planted=(exit_route[:,2]>.9999)&(exit_route[:,3]<1.)
    pairs=planted[1:]&planted[:-1]
    slide=np.linalg.norm(np.diff(exit_route[:,4:7],axis=0)[pairs],axis=1)
    results[label].update(kitchen_stance_pairs=int(len(slide)),max_kitchen_ankle_step_m=float(slide.max()))
    assert len(slide)>8 and slide.max()<.001
    assert during.max()<.001 and len(travel)>=12 and travel.max()<.001
tilt=foot[(foot[:,0]>=791)&(foot[:,0]<834)]
results['peak_forward_lean_frame']=int(tilt[tilt[:,9].argmax(),0])
results['lowest_pelvis_frame']=int(tilt[tilt[:,7].argmin(),0])
assert results['peak_forward_lean_frame']<results['lowest_pelvis_frame']
Path('review/feet.json').write_text(json.dumps(results,indent=2)+'\n')
print(results)
