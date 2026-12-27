"""P1 v0.3. World mm, Y up. Reuse BP-001's palm convention (reflected left)."""
import argparse
import json
from pathlib import Path
import numpy as np
from lib.hand_contact import solve, press
from lib.hand_motion import sample
from lib.hand_motion.__main__ import encode
from . import FPS, ROOT, ease, ry, pose as unscrew

# Phase boundaries are in seconds. Secure intervals include a small settling margin.
CATALOG = {
    'BP-001': ('扶瓶拧盖', 9.0),
    'BP-002': ('扶食材连续切片', 4.5),
    'BP-003': ('双柄苹果分瓣去芯器', 4.0),
    'BP-004': ('长杯左手交给右手', 5.0),
}
UP = np.array([0., 1., 0.])


def cylinder(center, radius, height):
    return dict(center=center, radius=radius, height=height, axis=UP.copy())


def grip(side, anchor, time, start, end, load, yaw=42, basis=None):
    """Use the fitted approach in both directions to clear the adjacent handle."""
    close = ease(time, start-.85, start)
    release = ease(time, end, end+.85)
    u = .2*(close-release)
    g = sample('HM-006', u, contact=True)
    if basis is None:
        basis = ry(-side*yaw) @ np.array([[0,0,-side],[-1,0,0],[0,1,0.]])
    wrist = anchor + basis @ (g['wrist']-g['prop']['center'])
    arm = solve([side*219,448,155], wrist, basis[:,2])
    return dict(arm=arm, basis=basis, joints=g['joints'] @ basis.T + wrist,
                drive=press(g,load)*(close-release), target=anchor.copy())


KNIFE = json.loads((ROOT/'knife.json').read_text())
CUTS = (1.13, 1.96, 2.79)
X = np.array([1.,0.,0.])


def box(center, *size):
    return dict(center=center, size=np.array(size,dtype=float))


def chop(t):
    # A vertical-grip cleaver starts and ends in the right hand, clear of the food.
    angle = np.deg2rad(-30)
    c,s = np.cos(angle),np.sin(angle)
    basis = np.array([[-1,0,0],[0,-c,s],[0,-s,-c]])
    left = grip(-1,np.array([-80.,38.,0.]),t,.90,3.60,.64,basis=basis)
    down = 0.
    feed = 0.
    phases = [(0,'reach'),(.9,'brace')]
    for i,start in enumerate(CUTS):
        down += ease(t,start,start+.30)-ease(t,start+.36,start+.65)
        phases.extend([(start,'cut'),(start+.36,'raise')])
        if i < len(CUTS)-1:
            feed += ease(t,start+.65,start+.82)
            phases.append((start+.65,'index'))
    phases.extend([(3.44,'clear'),(3.60,'release')])
    edge = np.array([30-15*feed+66*ease(t,3.44,4.28),96*(1-down),0.])
    handle = edge+[0,150,138]
    m = ry(-26) @ np.array([[0,0,-1],[-1,0,0],[0,1,0.]])
    wrist = handle - m @ KNIFE['center']
    right = dict(arm=solve([219,448,155],wrist,m[:,2]),basis=m,
                 joints=np.array(KNIFE['joints'])@m.T+wrist,
                 drive=(.59+.48*down)*np.array([1,.94,.92,.84,.68]),target=handle)
    props = dict(blade=box(edge+[0,50,0],2,100,130),
                 tang=box(edge+[0,94,97],12,12,76),
                 handle=cylinder(handle,20,120),
                 food=dict(center=-80*X+38*UP,axis=X.copy(),height=160,radius=38))
    # Pre-partition the last 45 mm. Open the kerf as the blade enters.
    for i,start in enumerate(CUTS):
        offset = sum(3*ease(t,k+.07,k+.17)+5*ease(t,k+.36,k+.61) for k in CUTS[i:])
        props['slice'+str(i+1)] = dict(center=38*UP+(37.5-15*i+offset)*X,
                                     axis=X.copy(),height=15,radius=38)
    return props,left,right,.90<=t<=3.60,True,phases


def divider(t):
    # Guided cutter on a stand. A stop holds the ring up until both grips engage.
    push = ease(t,1.18,2.42)
    y = 92-92*push
    l,r = (np.array([sign*157.,y+84,0.]) for sign in (-1,1))
    # Split the sphere into eight sectors around a fixed cylindrical core.
    spread = 11*ease(t,2.42,2.81)
    wedges = [spread*ry(45*i+22.5)[:,0] for i in range(8)]
    props = dict(leftHandle=cylinder(l,38,144),rightHandle=cylinder(r,38,144),
                 ring=dict(center=(y+10)*UP,radius=57,inner=52,height=20,axis=UP.copy()),
                 core=dict(center=(y+10)*UP,radius=12,inner=10,height=20,axis=UP.copy()),
                 apple=dict(center=46*UP,radius=46,coreRadius=11,sectorOffsets=wedges))
    # The two side struts leave the cutting aperture unobstructed.
    for sign,side in ((-1,'left'),(1,'right')):
        props[side+'Guide'] = cylinder(sign*157*X+(y+12)*UP/2,17,y+12)
        props[side+'Strut'] = box((y+10)*UP+sign*106*X,104,18,12)
    for i in range(8):
        m = ry(45*i)
        props['blade'+str(i)] = dict(box((y+9)*UP+32*m[:,0],40,18,1),basis=m)
    load = .15+.8*(ease(t,1.06,1.58)-ease(t,2.22,2.65))
    return (props,grip(-1,l,t,.89,3.10,load,68),grip(1,r,t,1.02,2.91,load,68),
            .89<=t<=3.10,1.02<=t<=2.91,
            [(0,'reach'),(1.02,'brace'),(1.18,'press'),(2.42,'seat'),
             (2.91,'releaseRight'),(3.10,'releaseLeft')])


def transfer(t):
    # Wait for the receiver at the midpoint. No parenting switch or height jump.
    a = ease(t,1.02,1.98)
    b = ease(t,3.04,4.0)
    c = np.array([-111+111*(a+b),122+73*(a-b),-10-29*(a-b)])
    l = c-56*UP
    r = c+56*UP
    # Park the idle wrist near the midpoint rather than following the distant cup.
    l -= b*np.array([111,-73,29])
    r += (1-a)*np.array([111,73,-29])
    take = ease(t,2.28,2.72)
    load = ease(t,.91,1.19)-ease(t,3.83,4.12)
    return (dict(flask=cylinder(c,38,244)),
            grip(-1,l,t,.88,2.76,load*(1-take)),
            grip(1,r,t,2.24,4.14,load*take),
            .88<=t<=2.76, 2.24<=t<=4.14,
            [(0,'reach'),(.88,'grasp'),(1.02,'lift'),(1.98,'offer'),
             (2.24,'overlap'),(2.76,'take'),(3.04,'lower'),(4.,'place'),(4.14,'release')])


def pose(time, action='BP-001'):
    if action not in CATALOG:
        raise ValueError('unknown BP action')
    if not np.isfinite(time) or not 0<=time<=CATALOG[action][1]:
        raise ValueError('time outside clip')
    if action=='BP-001':
        return unscrew(time)
    props,left,right,ls,rs,phases = {'BP-002':chop,'BP-003':divider,'BP-004':transfer}[action](time)
    phase = next(name for start,name in reversed(phases) if time>=start)
    return dict(action=action,time=time,phase=phase,props=props,left=left,right=right,
                leftSecure=bool(ls),rightSecure=bool(rs))


def export(action):
    if action=='BP-001':
        from .__main__ import export as original
        return original()
    name,duration = CATALOG[action]
    frames = []
    for i in range(round(duration*FPS)):
        frame = pose(i/FPS,action)
        for side in ('left','right'):
            frame[side]['arm'] = vars(frame[side]['arm'])
        frames.append(frame)
    return dict(action=action,title=name,fps=FPS,duration=duration,position='mm',angle='deg',
                credits=(ROOT.parent/'hand_motion'/'CREDITS.md').read_text()+
                '\nBP-002–004: adapted glass/knife grips, authored bimanual timing and IK. Derived motion CC BY 4.0.',
                frames=frames)


if __name__=='__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('action',choices=CATALOG)
    parser.add_argument('--out',required=True,type=Path)
    args = parser.parse_args()
    args.out.write_text(json.dumps(export(args.action),default=encode,allow_nan=False,
                                    ensure_ascii=False,separators=(',',':'))+'\n')
