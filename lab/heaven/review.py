"""Local stills and path diagnostics. Exit 3 is HOLD, never approval."""
import sys, subprocess, os, json, hashlib
from pathlib import Path
import numpy as np
from PIL import Image

here=Path(__file__).resolve().parent
root=here.parents[1]
def check(ok,reason):
    if not ok:
        raise ValueError(reason)

FRAMES=(15,96,124,156,214,281,312,350,429,489,556)
# Exact text exported by the accepted camera at 24 Hz, including endpoint,
# scene clearance probes and distances to moving references. No frame pixels.
PATH_LOCK='743c1b015636fec4d43000a2ac608da159ad0c1abbaa7bc61cef9b9a99e46a13'
def check_path_lock(log):
    lines=[s for s in log.splitlines() if s.startswith(('path,','range,','pov,'))]
    signature=hashlib.sha256(('\n'.join(lines)+'\n').encode()).hexdigest()
    check(signature==PATH_LOCK,'camera or clearance drift from round 2')
    return signature

def measure(log):
    rows={}
    for line in log.splitlines():
        name,*args=line.split(',')
        if name in ('path','range','pov'):
            rows.setdefault(name,[]).append([float(v) for v in args])
    p,r=(np.asarray(rows[n]) for n in ('path','range'))
    for a,w in [(p,9),(r,6)]:
        check(a.shape==(577,w) and np.isfinite(a).all() and np.array_equal(a[:,0],np.arange(577)), 'path data')
    pov=np.asarray(rows.get('pov',[]))
    check(pov.shape==(577,4) and np.array_equal(pov[:,0],p[:,0]) and np.isfinite(pov).all(),'pov data')
    head=r[:,3:]+np.array([0,1.48,0])-p[:,1:4]
    distance=np.linalg.norm(head,axis=1)
    gaze=(head*p[:,4:7]).sum(1)/distance
    check(np.allclose(distance,pov[:,2],atol=.001) and np.allclose(gaze,pov[:,1],atol=.001),'view geometry')
    check(gaze[0]>.9 and np.all(gaze[168:]<0) and np.count_nonzero(np.diff(np.signbit(gaze)))==1,'not a single pass')
    check(min(distance)>.8,'camera too close to head')
    def step(x):return np.linalg.norm(np.diff(x,axis=0),axis=1)
    forward=p[:,4:7]
    check(np.allclose(np.linalg.norm(forward,axis=1),1,atol=.0001),'aim')
    stats=dict(head_min_m=float(min(distance)),pass_frame=int(np.where(gaze<0)[0][0]),
               camera_step_m=max(step(p[:,1:4])),rider_step_m=max(step(r[:,3:])),
               max_turn_deg=float(np.degrees(2*np.arcsin(max(step(forward))*.5))),
               near_flock_m=min(r[:,1]),dragon_spine_m=min(r[:,2]),
               climb_m=r[-1,4]-r[0,4],path_m=sum(step(r[:,3:])))
    print(stats,flush=True)
    check(not p[:,7:].any(),'static probe')
    check(stats['camera_step_m']<3.2 and stats['rider_step_m']<3 and stats['max_turn_deg']<3,'camera jump')
    check(stats['near_flock_m']>3 and stats['dragon_spine_m']>20,'animal proximity')
    return stats

def capture(out,frames):
    import lighting
    lighting.verify()
    out.mkdir(parents=True,exist_ok=False)
    subprocess.run(['bash',str(here/'build'),str(out)],cwd=root,check=True)
    labels=['hero','clay','clay-left','clay-right','clear','air','side','mobile']
    files=[here/'build',here/'main.cpp',here/'review.py',here/'screen.py']
    for directory in [here,root/'lab/sky-gate',root/'lab/daylight',root/'films/skyroad',root/'lib/v10/vendor']:
        files.extend(directory.rglob('*.h'))
    sources={str(p.relative_to(root)):hashlib.sha256(p.read_bytes()).hexdigest() for p in files}
    result={'status':'HOLD','rgb':{},'source':hashlib.sha256(json.dumps(sources,sort_keys=True).encode()).hexdigest()}
    with (out/'track.csv').open('wb') as log,subprocess.Popen(
            [str(out/'heaven'),'1600','9',*map(str,frames)],cwd=root,stderr=log,
            env=dict({k:v for k,v in os.environ.items() if k!='SHAPES'},PROOF='1',OMP_NUM_THREADS='4'),stdout=subprocess.PIPE) as proc:
        for frame in frames:
            for name,w in zip(labels,[1600]+[512]*6+[384]):
                size=(w,w*9//16)
                raw=proc.stdout.read(size[0]*size[1]*3)
                check(len(raw)==size[0]*size[1]*3,'short frame')
                key=f'{frame:03}-{name}'
                result['rgb'][key]=hashlib.sha256(raw).hexdigest()
                im=Image.frombytes('RGB',size,raw)
                im.save(out/(key+'.png'),compress_level=1)
                if name=='hero':
                    a=np.asarray(im)
                    print(key,'highlight fraction',round(float((a>=253).all(2).mean()),5),flush=True)
            check(result['rgb'][f'{frame:03}-air']!=result['rgb'][f'{frame:03}-clear'],'missing atmosphere')
        check(proc.stdout.read()==b'' and proc.wait()==0,'unexpected stream')
    result['camera']=check_path_lock((out/'track.csv').read_text())
    result['path']=measure((out/'track.csv').read_text())
    (out/'report.json').write_text(json.dumps(result,indent=2)+'\n')

if __name__=='__main__':
    if sys.argv[1]=='compare':
        a,b=(json.loads((Path(x)/'report.json').read_text()) for x in sys.argv[2:])
        check(a==b and len(a['rgb'])==len(FRAMES)*8,'replay mismatch')
        print(len(a['rgb']),'decoded samples agree. Art review still required.')
    else:
        capture(Path(sys.argv[1]).resolve(),FRAMES)
    sys.exit(3)
