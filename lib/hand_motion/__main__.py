"""Export motion in mm, ready to sample in Blender or in our scene renderer."""
import argparse
import json
from pathlib import Path
import numpy as np
from . import CATALOG, DIGITS, TRACE, sample, _contacts, selection

def encode(o):
    if isinstance(o,np.ndarray):
        return o.round(5).tolist()
    if isinstance(o,np.generic):
        return o.item()
    raise TypeError(type(o))

def clip(action, side='right', fps=24, seconds=None, scale=1., contact=False, variant=None):
    row = CATALOG[action]
    key,source = selection(row['key'],variant)
    if seconds is None:
        seconds = sum(source['selected_seconds'])
    if fps<=0 or not np.isfinite(seconds) or seconds<=0:
        raise ValueError('expected positive fps and duration')
    n = max(1,round(seconds*fps))
    # Both endpoints are included, so playback covers exactly n intervals.
    frames = [dict(time=i/fps,**sample(action,i/n,side=side,scale=scale,contact=contact,variant=key))
              for i in range(n+1)]
    return dict(format='hand-motion/1',id=action,key=row['key'],fps=fps,seconds=n/fps,
                source=TRACE['source'],license=TRACE['license'],
                attribution='Schulz, Benken, Muschter, Seeling, Speidel, Fitzek, Cuevas Rivera (2025). Reach-to-Grasp Kinematics Dataset. Figshare.',
                changes='Derived. Palm alignment, filtering, phase resampling, fixed segment lengths. Optional mirroring and contact fitting.',
                trial=source['representative'],variant=key,side=side,scale=scale,contact=contact,
                digits=DIGITS,joints=['base','joint1','joint2','tip'],unit='mm',
                axes='right hand: +X little finger, +Y palm, +Z distal. Left hand mirrored in X.',
                frames=frames)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=CATALOG,nargs='?')
    p.add_argument('--side',choices=('right','left'),default='right')
    p.add_argument('--contact',action='store_true')
    p.add_argument('--scale',type=float,default=1.)
    p.add_argument('--seconds',type=float)
    p.add_argument('--fps',type=int,default=24)
    p.add_argument('--variant',choices=['p1','p2','p3','p4','p5'])
    p.add_argument('--out',type=Path)
    args=vars(p.parse_args())
    out=args.pop('out')
    if not args['action']:
        for key,data in CATALOG.items():
            print(key, data['title'], data['key'], '· fitted' if data['key'] in _contacts() else '')
    else:
        data=json.dumps(clip(**args),default=encode,allow_nan=False,separators=(',',':'))
        if out:out.write_text(data+'\n')
        else:print(data)
