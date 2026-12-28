"""Re-evaluate four arms at film rate. See hands.h for the ARM_LOG record layout."""
from pathlib import Path
import json, os, subprocess
from itertools import combinations
import numpy as np

b = Path(os.environ['B']).resolve()
log = b / 'tracking'
with log.open('w') as fd:
    subprocess.run([b/'film', *map(str, range(4320))], cwd=b, check=True,
                   env=dict(os.environ, ARM_LOG='1', ONLY_HANDS='1'), stderr=fd)
with log.open() as fd:
    rows = np.loadtxt(line[5:] for line in fd if line.startswith('HAND ')).reshape(4320,4,99)
assert np.isfinite(rows).all()
assert (rows[:,:,0] == np.arange(4320)[:,None]).all()
assert (rows[:,:,1:3] == [[0,-1],[0,1],[1,-1],[1,1]]).all()
points = rows[:,:,15:75].reshape(4320,4,5,4,3) * 1000
objects = rows[:,:,75:].reshape(4320,4,8,3) * 1000
joint = points.reshape(4320,4,20,3)
angles = np.degrees(np.arccos(rows[:,:,8].clip(-1,1)))
full = rows[:,:,4] == 1
mode = rows[:,:,3]
result = dict(frames=len(rows), arms=4, samples_per_arm=20, fps=24,
              scope='Joint samples in mm at frame times. These checks do not test every mesh face, palm, sleeve or in-between pose.')
def report(name, value, low=None, high=None):
    assert value.size and np.isfinite(value).all()
    bottom, top = float(value.min()), float(value.max())
    if low is not None: assert bottom >= low, (name, bottom)
    if high is not None: assert top <= high, (name, top)
    result[name] = [round(bottom,3),round(top,3)]

report('wrist_degrees',angles,0,60)
report('elbow_to_wrist_mm', rows[:,:,7]*1000, 240,310)
report('joint_height_above_worktop_mm',points[...,1],10)
report('max_digit_step_mm_per_frame',np.linalg.norm(np.diff(joint,axis=0),axis=-1).max(axis=(1,2)),high=92)
for i,j in combinations(range(4),2):
    dist = np.linalg.norm(joint[:,i,:,None]-joint[:,j,None,:],axis=-1)
    report(f'nearest_joints_{i}_{j}_mm',dist.min(axis=(1,2)),25)
def axis_distance(prop_id, left, right):
    d = joint-objects[:,:,prop_id,None]
    d[:,:,:,0] -= np.clip(d[:,:,:,0],left,right)
    return np.linalg.norm(d,axis=-1).min(axis=-1)
# Lead screw and wooden crank grip, measured to their centre lines.
report('lead_screw_mm',axis_distance(3,-283,-40)[1210:],19)
handle = axis_distance(2,-34,34)
report('crank_approach_and_exit_mm',handle[1210:],22)
grip = (mode==4)&full
report('crank_grip_mm',handle[grip],25,28)
report('crank_wrist_degrees',angles[grip],0,30)
report('open_palm_wrist_degrees',angles[(mode==1)&full],0,30)
for hand,fruit,label in [(1,1,'red'),(2,0,'green'),(1,0,'received')]:
    d = np.linalg.norm(joint[:,hand]-objects[:,hand,fruit,None],axis=-1).min(axis=1)
    selection = (mode[:,hand]==3)&full[:,hand]
    if hand==1: selection &= (np.arange(len(d))>=4200 if fruit==0 else np.arange(len(d))<4200)
    if label=='green': selection &= np.arange(len(d))<4275
    report(label+'_held_mm', d[selection], 55,66)
# Distinguish sliding with the index, opposing the thumb, lifting, and letting go.
times = np.arange(4320)/24
working = mode[:,1]==7
links = np.linalg.norm(np.diff(points[working,1],axis=2),axis=-1)
report('slice_length_variation_mm', np.ptp(links,axis=0), high=.04)
for i,j in combinations(range(5),2):
    a = points[working,1,i,:,None]
    b2 = points[working,1,j,None,:]
    report(f'slice_fingers_{i}_{j}_mm',np.linalg.norm(a-b2,axis=-1).min(axis=(1,2)),17)
report('slice_wrist_degrees',angles[working,1],0,52)
pinch = (times>=38.32)&(times<=42.79)
assert (working[pinch] & full[pinch,1]).all()
pads = points[pinch,1,:,3]
report('slice_pinch_mm',np.linalg.norm(pads[:,0]-pads[:,4],axis=-1),21.6,22)
rim = objects[pinch,1,7] - [29,0,0]
for j,expected in ((0,9.8),(4,12)):
    report(f'slice_pad_{j}_to_rim_mm', np.linalg.norm(pads[:,j]-rim,axis=1),expected-.12,expected+.12)
assert np.max(np.linalg.norm(.5*(pads[:,0]+pads[:,4])-rim,axis=1)) < 1.2
# Check that fruit does not move independently of both the hand and spindle.
# An apple can move while attached to the machine during a crank pass.
for obj,name,pose in ((0,'green',3),(1,'red',3),(7,'sample',7)):
    pos = objects[:,0,obj]
    moved = np.linalg.norm(np.diff(pos,axis=0),axis=-1) > .15
    supported = ((mode==pose)&(rows[:,:,4]>.99)).any(axis=1)
    if obj!=7:
        supported |= np.linalg.norm(pos-objects[:,0,3],axis=1)<.1
    loose = np.flatnonzero(moved & ~(supported[:-1]&supported[1:]))
    assert not len(loose), (name,loose)
    result[name+'_unsupported_steps'] = len(loose)

# Both ends must stay supported during the stretch and the new hand must
# already be in position when the other lets go of the green apple.
def check_pose(start,stop,hand,pose):
    active = (np.arange(4320)/24>=start)&(np.arange(4320)/24<=stop)
    assert active.any() and (mode[active,hand]==pose).all()
    assert (rows[active,hand,4]>=.999).all()
    result.setdefault('action_frames',{})[f'{start}-{stop}_hand{hand}'] = int(active.sum())

for hand in (2,3):
    check_pose(50.41,54.06,hand,8)
for start,stop in ((61.18,62.7),(80.95,96.36),(101.41,102.39),(129.22,146.22)):
    check_pose(start,stop,0,4)
check_pose(65.32,65.71,1,5)
check_pose(106.07,106.89,2,6)
check_pose(148.42,171.67,3,9)
check_pose(150.74,169.63,2,10)
check_pose(175.08,178.09,2,3)
check_pose(178.05,179.95,1,3)
Path('review/hands.json').write_text(json.dumps(result,indent=2)+'\n')
print('Checked 4320 frames, four hands, five fingers and four points per finger.')
