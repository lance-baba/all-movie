"""Continuous time camera blocking and geometric checks, no video output."""
from pathlib import Path
import argparse
import json
import numpy as np
import subprocess

# absolute seconds, x y z (metres), yaw pitch horizontal FOV (degrees).
# Last column on each row is the time at rest *after* arrival.
# Kitchen counter, pot, mug, sink, then a look back along the worktop.
FIRST = [
    (0,    1.19,1.35,-.69,   8,-21,57,   6),
    (22,    .97,1.49, .11,  -6,-14,66,   7),
    (50,   -.01,1.39,-.41,  -8,-16,58,  12),
    (79,   -.33,1.30,-.80,  10,-18,52,  11),
    (114,  -.99,1.46,-.40, -13,-22,58,   7),
    (148, -1.15,1.40, .83, -61,-19,62,  10),
    (174,  -.95,1.51,1.29, -47,-14,66,   6),
]
# Two more legs exercise longer state and resuming past five minutes.
MORE = [
    (206,-1.29,1.25,.67,  -68,-21,55,12),
    (246, -.48,1.42,.64,  -48,-16,64,8),
    (277, -.18,1.45,.65,  -18,-14,68,7),
    (300, -.27,1.33,-.29,   4,-14,57,14),
    (340,  .85,1.44, .22,  13,-16,66,20),
    (387, 1.06,1.40,-.12,  41, -3,56,11),
    (427, 1.19,1.51, .79,  56,-17,61,8),
    (455, 1.53,1.28, .47,  66,-13,54,11),
    (501,  .49,1.54,1.25,  38,-10,65,7),
    (534, -.01,1.52,1.51,  -3,-10,67,6),
]
FPS=24

def camera(frame):
    t=frame/FPS
    points=FIRST+MORE
    if not 0<=t<540:
        raise ValueError('Outside the test timeline')
    for a,b in zip(points,points[1:]):
        if t<b[0]:
            start=a[0]+a[-1]
            u=max(0.,(t-start)/(b[0]-start))
            w=u**3*(10+u*(-15+6*u))
            return tuple(v+(z-v)*w for v,z in zip(a[1:-1],b[1:-1]))
    return points[-1][1:-1]

def block(a,b):
    return np.array([(f,*camera(f)) for f in range(a,b)],dtype=float)

def check(exe,dest,seconds):
    n=seconds*FPS
    samples=block(0,n)
    assert samples.shape==(n,7) and np.isfinite(samples).all()
    # Split in non-round chunks, overlap once and reassemble backwards.
    stride=317
    chunks=[]
    for s in reversed(range(0,n,stride)):
        a=max(0,s-1)
        b=min(n,s+stride)
        chunk=block(a,b)
        assert np.array_equal(chunk,samples[a:b])
        chunks.append(chunk[s-a:])
    assert np.array_equal(np.concatenate(chunks[::-1]),samples)
    path=dest/f'track-{seconds}.txt'
    np.savetxt(path,samples,fmt=['%d']+['%.9f']*6)
    out=subprocess.check_output([exe,path,'probe'],cwd=dest)
    data=np.loadtxt(out.splitlines())
    assert data.shape==(n,5) and np.array_equal(data[:,0],np.arange(n))
    assert np.isfinite(data).all()
    vel=np.diff(samples[:,1:],axis=0)*FPS
    w=np.linalg.norm(vel[:,:3],axis=1)
    pan=np.linalg.norm(vel[:,3:5],axis=1)
    result=dict(seconds=seconds,frames=n,fps=FPS,segments=len(chunks),
        distance_m=float(w.sum()/FPS),max_speed_m_s=float(w.max()),
        max_pan_tilt_deg_s=float(pan.max()),max_fov_deg_s=float(np.abs(vel[:,5]).max()),
        max_speed_change_m_s2=float(np.linalg.norm(np.diff(vel[:,:3],axis=0),axis=1).max()*FPS),
        min_lens_sample_m=float(data[:,1].min()),min_centre_depth_m=float(data[:,2].min()),
        min_grid_depth_m=float(data[:,3].min()),crossings=int(data[:,4].sum()))
    print(json.dumps(result,indent=2))
    assert result['crossings']==0 and result['min_grid_depth_m']>.14
    assert result['min_lens_sample_m']>.10
    assert result['max_speed_m_s']<.20 and result['max_pan_tilt_deg_s']<5
    return result

def run():
    p=argparse.ArgumentParser()
    p.add_argument('exe',type=Path)
    p.add_argument('output',type=Path)
    p.add_argument('--stills',action='store_true')
    args=p.parse_args()
    dest=args.output.resolve()
    dest.mkdir(exist_ok=True,parents=True)
    exe=args.exe.resolve()
    results=[check(exe,dest,s) for s in (180,540)]
    (dest/'metrics.json').write_text(json.dumps(results,indent=2)+'\n')
    if args.stills:
        rows=[(i,*camera(FPS*t)) for i,t in enumerate((0,22,50,79,114,148,174,387,455))]
        path=dest/'stops.txt'
        np.savetxt(path,rows,fmt=['%d']+['%.9f']*6)
        subprocess.run([exe,path,'stills'],cwd=dest,check=True,stdout=subprocess.DEVNULL)

if __name__=='__main__':
    run()
