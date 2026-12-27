"""BP-001: coupled bottle stabilization and cap removal, distances in mm, angles in degrees."""
import json
from pathlib import Path
import numpy as np
from lib.hand_motion import sample,chain,smooth,RADII
from lib.hand_contact import solve

ROOT=Path(__file__).resolve().parent
with np.load(ROOT/'paired.npz',allow_pickle=False) as f:
    TRACE=f['trace'].astype(float)
    PEAKS=f['peaks'].mean(0)
FIT=json.loads((ROOT/'cap.json').read_text())
BASE=np.array(FIT['q'])
BONES=np.array(FIT['bones'])
CENTER=np.array(FIT['center'])
BOTTLE=np.array([-57.,72.,-10.])
DURATION=9.
FPS=24
SEGMENTS=('approach','brace','turn','reset','lift','carry','place','release')
def ease(t,a,b):
    return float(smooth((t-a)/(b-a)))

def ry(angle):
    c,s=np.cos(np.deg2rad(angle)),np.sin(np.deg2rad(angle))
    return np.array([[c,0,s],[0,1,0],[-s,0,c]])

def signals(time):
    src=np.interp(time,[0,1.5,5.55,6.08,6.88,7.65,8.32,9],
                  [5.95,7.45,11.5,13.35,14.24,15.18,15.58,16.66])
    live=np.array([np.interp(src,TRACE[:,0],x) for x in TRACE[:,1:].T])
    return src,live

def drive(src):
    cap,hand,loose=0.,0.,0.
    phase='brace'
    for i,peak in enumerate(PEAKS):
        start,end=peak-.23,peak+.158
        twist=ease(src,start,end)
        back=ease(src,end+.066,end+.225) if i!=4 else 0.
        cap+=twist
        hand+=twist-back
        if i!=4:
            loose+=ease(src,end+.001,end+.067)*(1-ease(src,end+.225,end+.284))
        if start<=src<=end:phase='turn'
        elif i!=4 and end<src<PEAKS[i+1]-.25:phase='reset'
    return cap,hand,loose,phase

def pose(time):
    if not np.isfinite(time) or not 0<=time<=DURATION:
        raise ValueError('expected 0 to 9 seconds')
    src,data=signals(time)
    fl,fr,ri,li,zl,zr,distance=data
    turns,hand,loose,phase=drive(src)
    if time<1.04:phase='approach'
    elif time>=7.63:phase='release'
    elif time>=7.02:phase='place'
    elif time>=6.22:phase='carry'
    elif time>=5.52:phase='lift'
    lift=ease(time,5.52,6.29)
    slide=ease(time,6.12,7.36)
    down=ease(time,6.72,7.63)
    center=BOTTLE+[180*slide,117+turns*1.5+52*lift-230*down,56*slide]
    # Hold with the left hand while the opposing hand turns. Delay withdrawal for stability.
    release=ease(time,6.24,7.72)
    approach=ease(src,6.05,7.12)
    left_u=.29*approach+.21*ease(time,1.24,1.56)+.5*release
    grip=sample('HM-006',left_u,contact=True)
    # Reflect the complete right-hand palm frame once to use the same anatomical renderer.
    L=ry(19+1.3*np.clip((li+.18)/.22,-1,1)+.24*fl)@np.array([[0,0,1],[-1,0,0],[0,1,0.]])
    lw=BOTTLE+L@(grip['wrist']-grip['prop']['center'])
    free=1-approach+release
    withdraw=(1-ease(time,0,.48))+ease(time,7.7,8.81)
    lw+=np.array([-62*withdraw,free*(28+zl*250),15*withdraw])
    lp=grip['joints']@L.T+lw
    left=solve([-219,448,145],lw,L[:,2],pole=[-.096,-.017,.049])
    lpad=np.clip((.36+.78*fl/6.45+.12*np.clip((-li-.15)*4,0,1))*(1-free),0,1.3)
    # Counterclockwise is positive around world up. A stopped lid does not follow the return stroke.
    wrist_turn=-48+32*hand+9*slide
    R=ry(wrist_turn)@np.array([[0,0,-1],[0,-1,0],[-1,0,0.]])
    approach_r=ease(src,6.12,7.49)
    release_r=ease(time,7.63,8.81)
    free_r=1-approach_r+release_r
    opening=loose*(.82+.18*np.clip((.27-ri)/.2,0,1))+free_r
    # Open the finger fan radially before changing purchase. Project to the fixed lengths.
    delta=BASE-CENTER
    delta[:,:,1]=0
    delta/=np.maximum(np.linalg.norm(delta,axis=-1,keepdims=True),1)
    motion=BASE+opening*delta*np.array([0,2,7,15])[None,:,None]
    q=chain(BASE[:,0],np.diff(motion,axis=1),BONES)
    rw=center-R@CENTER
    h=ease(time,7.63,8.23)
    rw+=np.array([114*(1-approach_r)**6+72*release_r**5,
        73*(1-approach_r)+78*h+loose*(6+np.clip((zr-.03)*140,0,3)),
        (1-approach_r)**5*np.clip(30+distance*105,30,98)+80*release_r**4])
    rp=q@R.T+rw
    right=solve([219,448,123],rw,R[:,2],pole=[20.7,-7.1,10.55])
    rpad=np.clip((.43+.81*fr/2.9+.10*np.clip(ri*4,0,1))*(1-min(1,opening)),0,1.4)
    def pack(a,m,p,drive):
        return dict(arm=a,basis=m,joints=p,drive=drive*np.array([1,.94,.92,.84,.68]))
    return dict(time=time,sourceTime=src,phase=phase,stroke=min(5,int(turns)+1),
                angle=32*turns+9*slide,loosen=loose,cap=center,bottle=BOTTLE.copy(),
                left=pack(left,L,lp,lpad),right=pack(right,R,rp,rpad),
                glove=[fl,fr],leftSecure=1.17<=time<6.24,rightSecure=1.55<=time<7.64 and loose<.001)
