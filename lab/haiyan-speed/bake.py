"""Time a complete scene integration and store verified pre-rain layers."""
import os,sys,json,hashlib,subprocess as sp,shutil
from pathlib import Path as P
from time import perf_counter as clock
src=P(__file__).resolve().parent
scene=src.parent/'haiyan-motion'
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def check(ok,msg):
    if not ok:raise RuntimeError(msg)
def read(p):return json.loads(p.read_text())
def binding(cache,bin):
    lock=read(scene/'lock.json')
    check(sha(cache/'motion')==lock['renderer'],'not the original renderer')
    for f,h in lock['files'].items():
        check(sha(scene/f)==h,'stale source '+f)
    files=['5/volume.bin','5/mesh.bin','5/volume.cfg','letters','motion','tracer.h']
    files+=sorted(p.name for p in cache.glob('*.inc'))
    return dict(lock=sha(scene/'lock.json'),audit=sha(scene/'review/audit.json'),
                inputs={f:sha(cache/f) for f in files},
                executables={f:sha(bin/f) for f in ('render','finish')})
def execute(cache,bin,root):
    check(os.getenv('OMP_NUM_THREADS')=='4','use four threads')
    bind=binding(cache,bin)
    expected=read(scene/'review/audit.json')['rawFrameHashes']
    root.mkdir(exist_ok=True)
    check(not (root/'layers.json').exists(),'completed run, use a fresh folder')
    log=root/'capture.jsonl'
    rows=[json.loads(s) for s in log.read_text().splitlines()] if log.exists() else []
    if rows:check(read(root/'inputs.json')==bind,'batch changed')
    else:(root/'inputs.json').write_text(json.dumps(bind,indent=2)+'\n')
    check(len(expected)==72 and len(rows)<=72,'bad timeline')
    for i,row in enumerate(rows):
        check(row['frame']==i and row['rgb']==expected[i] and row['layer']==sha(root/f'{i}.raw'),'invalid resume')
    for i in range(len(rows),72):
        check(shutil.disk_usage(root).free>240*1024**2,'low disk')
        raw=root/f'{i}.raw'
        rgb=root/'current.ppm'
        env=dict(os.environ,LAYER=str(raw))
        t=clock()
        sp.run([bin/'render','5','1600','7',rgb,'0',str(int(i==71)),str(i/71)],
               env=env,cwd=cache/'5',check=True,stderr=sp.DEVNULL)
        sec=clock()-t
        check(sha(rgb)==expected[i],'reference mismatch at '+str(i))
        row=dict(frame=i,seconds=round(sec,6),rgb=expected[i],layer=sha(raw),bytes=raw.stat().st_size)
        with log.open('a') as f: print(json.dumps(row),file=f)
        rows.append(row)
        print(i,round(sec,2),'s',flush=True)
    check(bind==binding(cache,bin),'inputs changed during bake')
    (root/'layers.json').write_text(json.dumps(dict(binding=bind,frames=rows),indent=2)+'\n')
if __name__=='__main__':execute(*(P(p).resolve() for p in sys.argv[1:]))
