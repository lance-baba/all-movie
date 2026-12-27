"""Reusable local hand kinematics. Lengths and positions are in millimetres."""
import json
from pathlib import Path
from functools import lru_cache

import numpy as np

ROOT = Path(__file__).resolve().parent
DIGITS = ('thumb', 'index', 'middle', 'ring', 'little')
NAMES = ('stick', 'ball', 'screw', 'box', 'knife', 'glass', 'assembly', 'disk')
TRACE = json.loads((ROOT/'research/counts.json').read_text())
CATALOG = {f'HM-{i:03}':dict(key=name, title=title, **TRACE['objects'][name])
           for i,(name,title) in enumerate(zip(NAMES, (
               '握杆', '抓球', '捏螺丝', '抓盒', '握刀柄', '握杯', '拿组合件', '捏圆片')),1)}
# Palm coordinates. Origin = estimated wrist centre. +X ulnar, +Y palmar, +Z forward.
OFFSET = np.array([22., -4., 4.])
RADII = np.array([[15,12,10,9],[10,9,8,7.5],[10,9,8,7.5],[9,8,7.5,7],[8.5,7,6,6]])
KNOTS = (0,25,39,64)


def unit(v):
    return v / np.maximum(np.linalg.norm(v,axis=-1,keepdims=True),1e-9)


def smooth(x):
    x = np.clip(x,0.,1.)
    return x*x*(3-2*x)


def selection(name, variant):
    record = TRACE['objects'][name]
    if variant is None:
        variant = record['default']
    if variant not in record['variants']:
        raise ValueError('expected p1 to p5')
    return variant,record['variants'][variant]


@lru_cache(maxsize=48)
def reference(name, variant=None):
    key,_ = selection(name,variant)
    with np.load(ROOT/'grasps.npz', allow_pickle=False) as d:
        path = d[f'{name}_{key}'][:,:,1:].astype(float)*.01 + OFFSET
    path.flags.writeable = False
    return path


def lengths(path):
    return np.median(np.linalg.norm(np.diff(path,axis=2),axis=-1),axis=0)


def chain(base, directions, bones):
    segments = unit(directions)*bones[...,None]
    return np.concatenate([base[:,None],base[:,None]+np.cumsum(segments,axis=1)],axis=1)


def phase_index(name, fraction, variant=None):
    if not np.isfinite(fraction) or not 0 <= fraction <= 1:
        raise ValueError('fraction must be within [0,1]')
    _,row = selection(name,variant)
    times = np.cumsum([0]+row['selected_seconds'])
    return float(np.interp(fraction*times[-1],times,KNOTS))


@lru_cache(maxsize=1)
def _contacts():
    return json.loads((ROOT/'contacts.json').read_text())


def sample(action, fraction, *, side='right', scale=1., contact=False, bones=None, variant=None):
    """Return a fresh pose, shape [5,4,3], and optional rigid prop in the wrist frame."""
    if side not in ('left','right') or not np.isfinite(scale) or scale<=0:
        raise ValueError('invalid side or scale')
    name = CATALOG[action]['key']
    key,_ = selection(name,variant)
    idx = phase_index(name, fraction,key)
    path = reference(name,key)
    i = min(63,int(idx))
    q = path[i]+(path[i+1]-path[i])*(idx-i)
    if bones is not None and contact:
        raise ValueError('baked contacts require the calibrated proportions')
    bones = lengths(path) if bones is None else np.asarray(bones,dtype=float)
    if bones.shape!=(5,3) or not np.all(np.isfinite(bones) & (bones>0)):
        raise ValueError('expected 5 x 3 positive segment lengths')
    axes = np.array([-1 if side=='left' else 1,1,1])
    prop = None
    wrist = np.zeros(3)
    if contact:
        if key != CATALOG[action]['default']:
            raise ValueError('contact requires the default capture')
        if name not in _contacts():
            raise ValueError(f'{action} has no fitted prop')
        preset = _contacts()[name]
        # Stabilize before lift and keep the grasp until the load is on the table.
        a,b,c,d = preset['blend']
        w = smooth((idx-a)/(b-a))*smooth((d-idx)/(d-c))
        q += w*(np.array(preset['pose'])-q)
        # Clear the near and far faces on the way in, not just at the final frame.
        if name=='disk':
            spread = w*(1-w)
            q[0,2:,1] += np.array([3,9])*spread
            q[1,2:,1] -= np.array([4,12])*spread
        if name=='glass':
            spread = 4*w*(1-w)
            q[1:,1:,1] -= np.array([10,24,32])*spread
            q[0,1:,1] += np.array([8,18,29])*spread
            q[0,1:,2] += np.array([2,9,15])*spread
        prop = {k:v for k,v in preset.items() if k not in ('pose','blend')}
        prop['center'] = np.array(prop['center'])*axes*scale
        if 'axis' in prop:
            prop['axis'] = np.array(prop['axis'])*axes
        for dim in ('radius','height'):
            if dim in prop:
                prop[dim] *= scale
        # Offset of wrist from the seated position, in the same palm basis.
        reach,arc = {
            'disk':([20,111,98],[11,58,41]),
            'glass':([11.075,62.92,84.42],[1.96,-26.40,-28.06]),
            'ball':([9.59,60,37.18],[11.11,-55.23,-96.80])
        }[name]
        away = smooth((b-idx)/b)+smooth((idx-c)/(64-c))
        wrist = -axes*scale*away*(np.array(reach)+(1-away)*np.array(arc))
        prop['attached'] = 25<=idx<=39
        prop['closed'] = bool(b<=idx<=c)
    pts = chain(q[:,0], np.diff(q,axis=1), bones)*axes*scale
    return dict(action=action, side=side, variant=key, phase=('reach' if idx<25 else 'hold' if idx<=39 else 'release'),
                joints=pts, radii=RADII*scale, prop=prop, wrist=wrist)
