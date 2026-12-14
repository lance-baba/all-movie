"""Time an empty-cache take. The only image-like input is the original lettering mask."""
from pathlib import Path
import os, subprocess as sp, sys, time, json, hashlib, shutil, tempfile
src=Path(__file__).resolve().parent
repo=src.parent.parent
kit,binary,out=[Path(p).resolve() for p in sys.argv[1:4]]
mode=int(sys.argv[4])
if mode not in (2,4,5): raise ValueError(mode)
out.mkdir(exist_ok=False)
def sha(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
control=json.loads((src.parent/'haiyan-speed/review/integration.json').read_text())['binding']['inputs']
def run(cmd,wd,**kw):
    sp.run(cmd,cwd=wd,env=dict(os.environ,OMP_NUM_THREADS='4',OPENBLAS_NUM_THREADS='1'),check=True,**kw)
with tempfile.TemporaryDirectory(dir=out) as folder:
    tmp=Path(folder)
    mesh=tmp/'5'
    start=time.perf_counter()
    mesh.mkdir()
    shutil.copyfile(kit/'source/letters',tmp/'letters')
    run([kit/'static/lens','5'],mesh)
    run(['node',repo/'lib/cinema/bake.mjs'],mesh)
    checks={k:sha(tmp/k) for k in ['letters','5/mesh.bin','5/volume.cfg','5/volume.bin']}
    for k,h in checks.items():
        if control[k]!=h:raise ValueError(k)
    t=time.perf_counter()
    with (out/'times.csv').open('w') as fp:run([binary,str(mode),'0','71',out],mesh,stdout=fp)
    end=time.perf_counter()
record=dict(mode=mode,threads=4,setup=t-start,render=end-t,total=end-start,
    inputs=checks,programSha=sha(binary),source={p.name:sha(p) for p in [src/'build.py',*sorted(src.glob('*.inc'))]})
(out/'run.json').write_text(json.dumps(record,indent=2)+'\n')
print(record['total'],flush=True)
