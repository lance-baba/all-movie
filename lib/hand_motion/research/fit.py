"""Offline nonlinear fit of three props, in mm. Run with python -m lib.hand_motion.research.fit."""
import json
import numpy as np
from scipy.optimize import least_squares
from .. import ROOT, RADII, OFFSET, reference, lengths, chain, unit

PRESETS = {
 'disk': dict(radius=35, height=7, axis=[0.,.64,-.7683749085],
              center=[-48,93,109], blend=[0,18,49,64]),
 'glass':dict(radius=38,height=112,axis=[1.,0.,0.],center=[-22,56,83],blend=[8,22,47,60]),
 'ball':dict(radius=32,center=[-24,53,71],blend=[8,23,44,58])}


def sdf(p, prop):
    d = p-prop['center']
    if 'axis' not in prop:
        return np.linalg.norm(d,axis=-1) - prop['radius']
    h = d @ np.asarray(prop['axis'])
    r = np.linalg.norm(d-h[...,None]*prop['axis'],axis=-1)
    a = r-prop['radius']
    b = abs(h)-prop['height']/2
    return np.minimum(np.maximum(a,b),0)+np.hypot(np.maximum(a,0),np.maximum(b,0))


def links(q):
    u = np.linspace(0,1,9)[None,None,:,None]
    points = q[:,1:,None]*u+q[:,:-1,None]*(1-u)
    r = RADII[:,1:,None]*u[...,0]+RADII[:,:-1,None]*(1-u[...,0])
    return points,r


def fit(name, spec):
    path = reference(name)
    rest = np.median(path[28:37],axis=0)
    bones = lengths(path)
    ori = np.diff(rest,axis=1)
    prop = dict(spec,center=np.array(spec['center'])+OFFSET)
    def solve(v):
        d = v.reshape(5,3,3)
        q = chain(rest[:,0],d,bones)
        p,r = links(q)
        gap = sdf(p,prop)-r
        # Tip targets plus nonpenetration at regular intervals on every bone.
        err = [((np.linalg.norm(d,axis=-1)-bones)*.5).ravel(),(d-ori).ravel()*.17,
               np.minimum(gap,0).ravel()*10]
        lateral = np.diff(q[1:,:,0],axis=0)
        err.append(np.minimum(lateral-np.array([15,15,13,12]),0).ravel()*5)
        for i in range(5):
            for j in range(i):
                delta = np.linalg.norm(q[i,1:,None]-q[j,None,1:],axis=-1)
                err.append(np.minimum(delta-RADII[i,1:,None]-RADII[j,None,1:]-.3,0).ravel()*2)
        if name=='disk':
            n = np.array(prop['axis'])
            edge = prop['center']-23*np.array([0.,-n[2],n[1]])
            target = np.array([edge+n*(3.5+RADII[0,3]),edge-n*(3.5+RADII[1,3])])
            err.append((q[:2,3]-target).ravel()*25)
        else:
            err.append(gap[:,-1,-1]*20)
        return np.concatenate(err)
    out = least_squares(solve,ori.ravel(),max_nfev=160)
    q = chain(rest[:,0],out.x.reshape(5,3,3),bones)
    p,r = links(q)
    print(name, (sdf(p,prop)-r).min(), sdf(q[:,3],prop)-RADII[:,3])
    print(np.rint(q-OFFSET).astype(int).reshape(5,-1))
    return dict(prop,center=prop['center'].tolist(),pose=q.round(5).tolist())


if __name__=='__main__':
    result = {k:fit(k,v) for k,v in PRESETS.items()}
    (ROOT/'contacts.json').write_text(json.dumps(result,indent=1)+'\n')
