"""Export a fitted hand, elbow and shoulder in world space."""
import argparse,json
from pathlib import Path
import numpy as np
from lib.hand_motion import CATALOG,TRACE
from lib.hand_motion.__main__ import encode
from . import place

ACTIONS={'HM-008':89.,'HM-006':56.,'HM-002':66.}

def export(action,side='right',fps=24,seconds=4):
    if action not in ACTIONS or fps<=0 or seconds<=0:
        raise ValueError('invalid export settings')
    n=max(1,round(fps*seconds))
    # A table-top placement example. Mirror the whole stage for the other arm.
    m=np.array([[0,0,-1.],[-1.,0,0],[0,1.,0]])
    reflect=np.diag([-1.,1.,1.]) if side=='left' else np.eye(3)
    m=reflect@m@reflect
    timing=CATALOG[action]['selected_seconds']
    knots=np.cumsum([0]+timing)
    knots=knots/knots[-1]
    frames=[]
    for i in range(n+1):
        t=i/n
        f=np.interp(t,[0,.3,.62,1],knots)
        x=np.clip(min((t-.3)/.12,(.62-t)/.12),0,1)
        lift=x*x*(3-2*x)
        center=reflect@np.array([-45.,ACTIONS[action]+79*lift,26*lift])
        p=place(action,f,center,m,reflect@[392.,388.,-135.],side=side,load=lift,
                pole=reflect@[0,.05,-.14])
        a=p.pop('arm')
        frames.append(dict(time=i/fps,shoulder=a.shoulder,elbow=a.elbow,wrist=a.wrist,
                           wristAngle=a.bend,elbowFlexion=a.flexion,**p))
    return dict(action=action,side=side,unit='mm',angle='degrees',fps=fps,seconds=n/fps,
                source=TRACE['source'],license=TRACE['license'],
                attribution='Schulz, Benken, Muschter, Seeling, Speidel, Fitzek, Cuevas Rivera (2025). Reach-to-Grasp Kinematics Dataset. Figshare.',
                changes='Adapted finger motion. Synthetic arm, pad response and prop trajectories. Left hand mirrored.',
                frames=frames)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=ACTIONS)
    p.add_argument('--side',choices=('left','right'),default='right')
    p.add_argument('--fps',type=int,default=24)
    p.add_argument('--seconds',type=float,default=4)
    p.add_argument('--out',type=Path,required=True)
    args=vars(p.parse_args())
    out=args.pop('out')
    out.write_text(json.dumps(export(**args),default=encode,allow_nan=False,separators=(',',':'))+'\n')
