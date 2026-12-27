"""Offline HM-005 fit for a 40 mm upright vegetable chopper handle."""
from pathlib import Path
import json
import numpy as np
from scipy.optimize import least_squares
from lib.hand_motion import RADII, chain, sample
from lib.hand_motion.research.fit import links


def fit():
    seed = sample('HM-005', .5)['joints']
    rest = np.diff(seed,axis=1)
    bones = np.linalg.norm(rest,axis=-1)
    center = np.array([0.,39.,87.])
    def gap(p,r):
        return np.linalg.norm((p-center)[...,1:],axis=-1)-20-r

    def loss(v):
        d = v.reshape(5,3,3)
        q = chain(seed[:,0],d,bones)
        p,r = links(q)
        errors = [(d-rest)*.16, np.linalg.norm(d,axis=-1)-bones,
                  35*np.minimum(gap(p,r),0), 45*gap(q[:,3],RADII[:,3]),
                  20*np.minimum(np.diff(q[1:,:,0],axis=0)-[15,15,13,12],0),
                  15*np.maximum(abs(p[...,0])+r-60,0)]
        for i in range(1,5):
            for j in range(i):
                distances = np.linalg.norm(q[i,1:,None]-q[j,None,1:],axis=-1)
                errors.append(8*np.minimum(distances-RADII[i,1:,None]-RADII[j,None,1:],0))
        return np.concatenate([e.ravel() for e in errors])
    out = least_squares(loss,rest.ravel(),max_nfev=250)
    q = chain(seed[:,0],out.x.reshape(5,3,3),bones)
    print(gap(*links(q)).min(),gap(q[:,3],RADII[:,3]))
    return dict(center=center.tolist(),joints=q.round(6).tolist())


if __name__=='__main__':
    Path(__file__).resolve().parents[1].joinpath('knife.json').write_text(json.dumps(fit())+'\n')
