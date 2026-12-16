"""Serial main-only benchmark. Reads raw RGB in memory, checks it and discards it."""
import hashlib,json,os,subprocess,sys
from contextlib import redirect_stdout
from pathlib import Path
from changes import BASE
from review import root,check,check_path_lock
from screen import audit
from check_research import verify_source

FRAMES=(214,312,350)
SIZE=1600*900*3

def measure(folder,receipt):
    env=dict(os.environ,OMP_NUM_THREADS='4',OPENBLAS_NUM_THREADS='1')
    for k in ['PROOF','SHAPES','HEAVEN_REFERENCE']:
        env.pop(k,None)
    p=subprocess.run([folder.resolve()/'heaven','1600','9',*map(str,FRAMES)],
                     env=env,check=True,capture_output=True)
    check(len(p.stdout)==SIZE*len(FRAMES),'wrong output length')
    for i,f in enumerate(FRAMES):
        digest=hashlib.sha256(p.stdout[i*SIZE:(i+1)*SIZE]).hexdigest()
        check(digest==receipt['rgb'][f'{f:03}-hero'],'wrong output '+str(f))
    log=p.stderr.decode()
    check_path_lock(log)
    cost=[r.split(',') for r in log.splitlines() if r.startswith('cost,')]
    check(len(cost)==1 and cost[0][1]=='0','expected optimized build')
    return dict(zip(('setup','main_views','whole_run'),map(float,cost[0][2:])))

if __name__=='__main__':
    old,new=map(Path,sys.argv[1:])
    previous=json.loads(subprocess.check_output(['git','show',BASE+':lab/heaven/research-check.json'],cwd=root))
    with redirect_stdout(sys.stderr):
        current=audit(new)[0]
    verify_source(current)
    print(json.dumps(dict(frames=FRAMES,previous=measure(old,previous),
                          current=measure(new,current)),indent=2))
