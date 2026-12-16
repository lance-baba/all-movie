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

def measure(log):
    rows={}
    for line in log.splitlines():
        name,*args=line.split(',')
        if name in ('path','range'):
            rows.setdefault(name,[]).append([float(v) for v in args])
    p,r=(np.asarray(rows[n]) for n in ('path','range'))
    for a,w in [(p,9),(r,6)]:
        check(a.shape==(577,w) and np.isfinite(a).all() and np.array_equal(a[:,0],np.arange(577)), 'path data')
    def step(x):return np.linalg.norm(np.diff(x,axis=0),axis=1)
    forward=p[:,4:7]
    check(np.allclose(np.linalg.norm(forward,axis=1),1,atol=.0001),'aim')
    stats=dict(camera_step_m=max(step(p[:,1:4])),rider_step_m=max(step(r[:,3:])),
               max_turn_deg=float(np.degrees(2*np.arcsin(max(step(forward))*.5))),
               near_flock_m=min(r[:,1]),dragon_spine_m=min(r[:,2]),
               climb_m=r[-1,4]-r[0,4],path_m=sum(step(r[:,3:])))
    print(stats,flush=True)
    check(not p[:,7:].any(),'static probe')
    check(stats['camera_step_m']<3.2 and stats['rider_step_m']<3 and stats['max_turn_deg']<3,'camera jump')
    check(stats['near_flock_m']>3 and stats['dragon_spine_m']>20,'animal proximity')
    return stats

def capture(out,frames):
    out.mkdir(parents=True,exist_ok=False)
    subprocess.run(['bash',str(here/'build'),str(out)],cwd=root,check=True)
    labels=['hero','clay','clay-left','clay-right','clear','air','side','mobile']
    result={'status':'HOLD','rgb':{}}
    with (out/'track.csv').open('wb') as log,subprocess.Popen(
            [str(out/'heaven'),'1600','9',*map(str,frames)],cwd=root,stderr=log,
            env=dict(os.environ,PROOF='1',OMP_NUM_THREADS='4'),stdout=subprocess.PIPE) as proc:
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
    result['path']=measure((out/'track.csv').read_text())
    (out/'report.json').write_text(json.dumps(result,indent=2)+'\n')

if __name__=='__main__':
    if sys.argv[1]=='compare':
        a,b=(json.loads((Path(x)/'report.json').read_text()) for x in sys.argv[2:])
        check(a==b and len(a['rgb'])==48,'replay mismatch')
        print('48 decoded samples agree. Art review still required.')
    else:
        capture(Path(sys.argv[1]).resolve(),[15,124,214,312,429,556])
    sys.exit(3)
