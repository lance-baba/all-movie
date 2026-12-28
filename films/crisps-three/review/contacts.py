"""Validate rendered arm targets and the onset of the lift, using frame diagnostics."""
import os, json
from pathlib import Path
import sys
import numpy as np
b=Path(os.environ['B'])
if not (b/'pose.log').exists() or (b/'pose.log').stat().st_mtime < (b/'film').stat().st_mtime:
    import subprocess
    subprocess.run(['python','-B','review/scan.py'],check=True)
sys.path.insert(0,str(Path.cwd()))
from shoot import board,stops
def at_time(shot,when):
    # First frame whose rig clock crosses the pickup time.
    (a,_,_,q,r,_),end=next((item,e) for item,e in zip(board,stops) if item[2]==shot and item[3]<=when<item[4])
    return a+int(np.ceil((when-q)/(r-q)*(end-a)))
def read(file):
    return np.array([s.split()[1:] for s in file.read_text().splitlines() if s.startswith('IK ')],float)
actual,plan=read(b/os.environ.get('TRACE','full.log')),read(b/'pose.log')
assert np.isfinite(actual).all() and np.array_equal(actual,plan)
frames=set(map(int,actual[:,0]))
assert {i for i in range(710,1418)}<=frames
data={'units':'metres','purpose':'wrist targets and timing only, not mesh collision tests',
      'ik_rows':len(actual),'frames_with_arm_rigs':len(frames),'arm_span':.614,'max_reach':float(max(actual[:,5])),
      'overreach_count':int(sum(actual[:,5]>.614)),'take_matches_pose_scan':True}
assert not data['overreach_count']
def interval(start,end,side,person=0):
    samples=actual[(actual[:,1]==person)&(actual[:,2]==side)&(actual[:,0]>=start)&(actual[:,0]<end)]
    assert np.array_equal(samples[:,0],np.arange(start,end))
    return samples
for side,name in [(-1,'right'),(1,'left')]:
    rest=interval(839,930,side)
    data['lap_'+name]={'wrist_center_m':rest[:,6:9].mean(axis=0).round(5).tolist(),
                        'max_drift_m':float(np.max(np.linalg.norm(rest[:,6:9]-rest[0,6:9],axis=1)))}
    assert data['lap_'+name]['max_drift_m']<.01
glide=interval(1139,1195,-1)
lift=interval(1210,1300,-1)
grip=int(lift[np.flatnonzero(lift[:,4]>.9999)[0],0])
data['sofa']={'glide_distance_x_m':round(float(np.ptp(glide[:,6])),5),'grip_frame':grip,'pump_lift_first_possible_frame':at_time('Seam',125.09),'peak_wrist_step_m':round(float(np.linalg.norm(np.diff(lift[:,6:9],axis=0),axis=1).max()),5)}
assert data['sofa']['glide_distance_x_m']>.075 and grip<data['sofa']['pump_lift_first_possible_frame']
assert np.min(interval(grip,1300,-1)[:,4])>.9999
for name,mode,start,end,side,actor in [
 ('opening_jar',1,0,55,1,0),('bite',3,345,388,1,0),('valve',4,476,500,1,0),
 ('carry_lid',5,1482,1525,-1,0),('brace_jar',1,1494,1615,1,0),('dock_pump',2,1569,1615,-1,0),
 ('press',4,1644,1646,-1,0),('stop',4,1829,1830,-1,0),
 ('hold_pump',2,1842,1969,-1,0),('remove_flake',4,1908,1919,-1,1),('retry',4,1988,1990,-1,0),
 ('remove_pump',2,2090,2130,-1,0),('indicate_seal',4,2142,2157,-1,1)]:
    seq=interval(start,end,side,actor)
    assert (seq[:,3]==mode).all() and (seq[:,4]>.9999).all()
    data[name]=[start,end-1]
Path('review/contacts.json').write_text(json.dumps(data,indent=2)+'\n')
print('OK',data['ik_rows'],'arm states, maximum reach',data['max_reach'],'m, grip frame',grip)
