"""Fit a top grasp around a 60 mm cap from the spherical-grasp reference."""
import json
import numpy as np
from pathlib import Path
from scipy.optimize import least_squares
from lib.hand_motion import sample,chain,reference,lengths,RADII
from lib.hand_motion.research.fit import links

def fit():
    q0=sample('HM-002',.5,contact=True)['joints']
    bones=lengths(reference('ball'))
    center=np.array([-4.,58.,96.])
    ori=np.diff(q0,axis=1)
    angle=np.radians([-125,135,98,62,25])
    targets=center+np.array([np.cos(angle),np.zeros(5),np.sin(angle)]).T*(30+RADII[:,-1,None])
    targets[:,1]+=np.array([1.,0.,2.,0.,-5.])
    def solve(v):
        d=v.reshape(5,3,3)
        q=chain(q0[:,0],d,bones)
        p,r=links(q)
        gap=np.linalg.norm((p-center)[...,[0,2]],axis=-1)-r-30
        err=[(np.linalg.norm(d,axis=-1)-bones).ravel(), (d-ori).ravel()*.31,
             np.minimum(np.maximum(gap,center[1]-16-r-p[...,1]),0).ravel()*12,(q[:,3]-targets).ravel()*34]
        sep=np.diff(q[1:,:,0],axis=0)
        err.append(np.minimum(sep-[14,15,14,11],0).ravel()*4)
        err.append((q[0,2]-np.array([-39,53,45]))*.75)
        err.append((q[0,1]-np.array([-32,38,17]))*.4)
        for i in range(5):
            for j in range(i):
                delta=np.linalg.norm(q[i,1:,None]-q[j,None,1:],axis=-1)
                err.append(np.minimum(delta-RADII[i,1:,None]-RADII[j,None,1:]-.3,0).ravel()*3)
        return np.concatenate(err)
    res=least_squares(solve,ori.ravel(),max_nfev=250)
    q=chain(q0[:,0],res.x.reshape(5,3,3),bones)
    print(q.round(1).reshape(5,12));print(np.linalg.norm(q[:,3]-targets,axis=1))
    return dict(q=q.round(6).tolist(),center=center.tolist(),bones=bones.round(6).tolist())

if __name__=='__main__':
    (Path(__file__).resolve().parents[1]/'cap.json').write_text(json.dumps(fit(),indent=1)+'\n')
