"""Compile rigid palm tracks and animate three fitted grasps. 24 fps in mm."""
import os, sys, math
from pathlib import Path
import numpy as np

sys.path.insert(0,'../..')
from lib.hand_motion import CATALOG, sample, phase_index, smooth
from lib.hand_motion.research.fit import links, sdf

def rot(y):
    s,c=math.sin(y),math.cos(y)
    return np.array([[c,0,s],[0,1,0],[-s,0,c]])

def key(i):
    shot, f = divmod(i,96)
    action = ('HM-008','HM-006','HM-002')[shot]
    row = CATALOG[action]
    timing = row['selected_seconds']
    # Preserve the natural reach and release durations; shorten the lab waiting time.
    t = f/24
    start = timing[0]
    end = 4-timing[2]
    frac = np.interp(t,[0,start,end,4],np.cumsum([0]+timing)/sum(timing))
    k = phase_index(row['key'],frac)
    pose = sample(action,frac,contact=True)
    prop = pose['prop']
    up = smooth((k-25)/4.5)*smooth((39-k)/4.5)
    turn = (-.28,.05,-.18)[shot]+(.20,.21,.17)[shot]*up
    m = rot(turn)@np.array([[0,0,-1],[-1,0,0],[0,1,0.]])
    center = np.array([-45.,(89.,56.,66.)[shot],0.])+np.array([-21.,79.,26.])*up
    wrist = center + m@(pose['wrist']-prop['center'])
    pts = pose['joints']@m.T + wrist
    p,r=links(pts)
    shape=dict(prop,center=center,axis=m@prop.get('axis',[1,0,0]))
    if shot==2:del shape['axis']
    gap=(sdf(p,shape)-r).min()
    floor=(p[...,1]-r).min()
    record=np.vstack([m.T,wrist,pts.reshape(-1,3),center,m@prop.get('axis',[1,0,0])])
    return record,gap,floor

if __name__=='__main__':
    data,gap,floor = zip(*(key(i) for i in range(288)))
    for a in (0,96,192):
        print(a, 'worst prop, table (mm)',min(gap[a:a+96]),min(floor[a:a+96]),
              'overlaps',[(i,round(float(gap[i]),1)) for i in range(a,a+96) if gap[i]<-.5])
    if min(gap)<-.5 or min(floor)<0:
        raise RuntimeError('hand clearance outside test limits')
    np.asarray(data,'<f4').tofile(Path(os.environ['B'])/'track.bin')
