"""Build the pinned programs from repository sources. No study images or reused bake."""
from pathlib import Path
import os, subprocess as sp, sys, time, json, hashlib, shutil
src=Path(__file__).resolve().parent
lab=src.parent
repo=lab.parent
out=Path(sys.argv[1]).resolve()
out.mkdir(exist_ok=False)
def sha(f):
    with f.open("rb") as fp: return hashlib.file_digest(fp,"sha256").hexdigest()
def run(cmd,wd):
    sp.run(cmd,cwd=wd,env=dict(os.environ,D=str(out/'static')),check=True)
t=time.perf_counter()
motion=lab/'haiyan-motion'
study=lab/'haiyan'
for key in ('art','plan'):
    run([sys.executable,'skills/cinematic/gate.py',study if key=='art' else motion,key],repo)
static=out/'static'
static.mkdir()
s=(lab/'understory/light.h').read_text()
(static/'diffuse.inc').write_text(s[s.index('float lum('):s.index('void expose(')])
run([sys.executable,repo/'lib/cinema/build.py'],study)
mesh=static/'5'
mesh.mkdir()
compileTime=time.perf_counter()-t
t=time.perf_counter()
run([static/'lens','5'],mesh)
run(['node',repo/'lib/cinema/bake.mjs'],mesh)
bakeTime=time.perf_counter()-t
t=time.perf_counter()
run([sys.executable,'build.py',out/'source',static],motion)
control=json.loads((lab/'haiyan-speed/review/integration.json').read_text())['binding']['inputs']
for name,h in control.items():
    if sha(out/'source'/name)!=h:raise ValueError('drift: '+name)
stats=dict(staticCompileAndGates=compileTime,meshAndBake=bakeTime,motionCompileAndChecks=time.perf_counter()-t,inputs=control)
(out/'setup.json').write_text(json.dumps(stats,indent=2)+'\n')
print(compileTime,bakeTime,stats['motionCompileAndChecks'])
