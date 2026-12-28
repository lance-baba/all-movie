"""Validate rendered arm targets and the onset of the lift, using frame diagnostics."""
import os, json
from pathlib import Path
import numpy as np
b=Path(os.environ['B'])
if not (b/'pose.log').exists() or (b/'pose.log').stat().st_mtime < (b/'film').stat().st_mtime:
    import subprocess
    subprocess.run(['python','-B','review/scan.py'],check=True)
def read(file):
    return np.array([s.split()[1:] for s in file.read_text().splitlines() if s.startswith('IK ')],float)
actual,plan=read(b/'full.log'),read(b/'pose.log')
assert np.isfinite(actual).all() and np.array_equal(actual,plan)
frames=set(map(int,actual[:,0]))
assert {i for i in range(1389,1935)}<=frames
data={'units':'metres','purpose':'wrist targets and timing only, not mesh collision tests',
      'ik_rows':len(actual),'frames_with_arm_rigs':len(frames),'arm_span':.614,'max_reach':float(max(actual[:,5])),
      'overreach_count':int(sum(actual[:,5]>.614)),'take_matches_pose_scan':True}
assert not data['overreach_count']
def interval(start,end,side,person=0):
    samples=actual[(actual[:,1]==person)&(actual[:,2]==side)&(actual[:,0]>=start)&(actual[:,0]<end)]
    assert np.array_equal(samples[:,0],np.arange(start,end))
    return samples
for side,name in [(-1,'right'),(1,'left')]:
    rest=interval(1612,1654,side)
    data['lap_'+name]={'wrist_center_m':rest[:,6:9].mean(axis=0).round(5).tolist(),
                        'max_drift_m':float(np.max(np.linalg.norm(rest[:,6:9]-rest[0,6:9],axis=1)))}
    assert data['lap_'+name]['max_drift_m']<.01
glide=interval(1756,1832,-1)
lift=interval(1857,1935,-1)
grip=int(lift[np.flatnonzero(lift[:,4]>.9999)[0],0])
data['sofa']={'glide_distance_x_m':round(float(np.ptp(glide[:,6])),5),'grip_frame':grip,'pump_lift_first_possible_frame':int(np.ceil(125.09*15)),'peak_wrist_step_m':round(float(np.linalg.norm(np.diff(lift[:,6:9],axis=0),axis=1).max()),5)}
assert data['sofa']['glide_distance_x_m']>.075 and grip<data['sofa']['pump_lift_first_possible_frame']
assert np.min(interval(grip,1935,-1)[:,4])>.9999
for name,mode,start,end in [('carry_lid',5,2422,2495),('dock_pump',2,2530,2580),('press',4,2630,2632)]:
    seq=interval(start,end,-1)
    assert (seq[:,3]==mode).all() and (seq[:,4]>.9999).all()
    data[name]=[start,end-1]
Path('review/contacts.json').write_text(json.dumps(data,indent=2)+'\n')
print('OK',data['ik_rows'],'arm states, maximum reach',data['max_reach'],'m, grip frame',grip)
