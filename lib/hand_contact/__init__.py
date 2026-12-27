"""Kinematic arm and soft fingertip controls. All positions and lengths in millimetres."""
from dataclasses import dataclass
import numpy as np
from lib.hand_motion import sample, smooth

def vec(v):
    a=np.asarray(v,dtype=float)
    if a.shape!=(3,) or not np.isfinite(a).all():
        raise ValueError('3 finite coordinates required')
    return a

def direction(v):
    n=np.linalg.norm(v)
    if n<1e-7:
        raise ValueError('undefined axis')
    return v/n

@dataclass(frozen=True)
class Arm:
    shoulder: np.ndarray
    elbow: np.ndarray
    wrist: np.ndarray
    bend: float
    flexion: float

def solve(shoulder, wrist, forward, *, upper=315., lower=265., pole=(0.,.05,-.14)):
    """Solve the elbow circle. Pole biases the preferred forearm direction in world axes."""
    s,w=vec(shoulder),vec(wrist)
    z=direction(vec(forward))
    d=np.linalg.norm(s-w)
    if not (np.isfinite([upper,lower]).all() and abs(upper-lower)<d<upper+lower):
        raise ValueError('target outside arm workspace or singular straight arm')
    axis=(s-w)/d
    hint=vec(pole)-z
    tangent=direction(hint-axis*np.dot(axis,hint))
    along=(lower**2-upper**2+d*d)/(2*d)
    elbow=w+axis*along+tangent*np.sqrt(max(0,lower**2-along**2))
    a,b=(elbow-s)/upper,(w-elbow)/lower
    angle=lambda x,y: float(np.degrees(np.arccos(np.clip(x@y,-1,1))))
    return Arm(s,elbow,w,angle(z,b),angle(a,b))

def press(pose, load=0.):
    """Drive in mm at each pad. The renderer redistributes it against the actual prop."""
    if not np.isfinite(load) or not 0<=load<=1:
        raise ValueError('normalized load expected')
    prop=pose['prop']
    if prop is None:
        return np.zeros(5)
    delta=pose['joints'][:,-1]+pose['wrist']-prop['center']
    if 'axis' in prop:
        a=delta@prop['axis']
        radial=np.linalg.norm(delta-a[:,None]*prop['axis'],axis=1)-prop['radius']
        h=abs(a)-prop['height']/2
        dist=np.minimum(np.maximum(radial,h),0)+np.hypot(np.maximum(radial,0),np.maximum(h,0))
    else:
        dist=np.linalg.norm(delta,axis=1)-prop['radius']
    gap=dist-pose['radii'][:,-1]
    size=pose['radii'][0,-1]/9
    return smooth(1-gap/(4*size))*size*(.48+.89*load)*np.array([1.,.94,.9,.82,.7])

def place(action,fraction,center,basis,shoulder,*,load=0.,side='right',scale=1.,**arm_options):
    """Place a fitted grasp in a right-handed orthonormal palm basis (columns X,Y,Z)."""
    m=np.asarray(basis,dtype=float)
    if m.shape!=(3,3) or not np.allclose(m.T@m,np.eye(3),atol=1e-6) or np.linalg.det(m)<0:
        raise ValueError('expected a proper orthonormal rotation')
    p=sample(action,fraction,contact=True,side=side,scale=scale)
    prop=p['prop']
    wrist=vec(center)+m@(p['wrist']-prop['center'])
    arm=solve(shoulder,wrist,m[:,2],**arm_options)
    posed=dict(prop,center=vec(center))
    if 'axis' in prop:
        posed['axis']=m@prop['axis']
    return dict(arm=arm,joints=p['joints']@m.T+wrist,drive=press(p,load),
                prop=posed,phase=p['phase'],basis=m,side=side,scale=scale)
