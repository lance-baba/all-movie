"""Motion experiment using studio's source, shot and review checks. Not a release master."""
from pathlib import Path as P
import json,os,sys,subprocess as sp,hashlib
root=P(__file__).resolve().parent
os.chdir(root)
sys.path.insert(0,str(root.parents[1]/'lib/v10rc'))
import studio as S
cache=P(os.getenv('STATIC','/tmp/cc-v2')).resolve()
d=P(os.getenv('MOTION','/tmp/mv')).resolve()
def run(*a,**kw):sp.run(list(map(str,a)),check=True,**kw)
def write(p,j):p.write_text(json.dumps(j,indent=2,ensure_ascii=False)+'\n')
parent=P('../carriage')
cfg,shots,key,raw=S.plan(parent,P('profile.json'),cache)
def dependencies():
 src=S.read(parent/'lock.json')
 files=[x for x in src['files'] if x.startswith('..')]+['profile.json','WORKSHEET.md','main.cpp','camera.cpp','resolve.cpp','shoot.py','build.py','experiment.py','driver.h','sound.py','verify_motion.py','scene.h','letters.py']
 return dict(engine=cfg['engine'],core=src['core'],proof=cfg['proof'],files={k:S.sha(P(k)) for k in files})
if sys.argv[1]=='lock':write(P('lock.json'),dependencies())
run(sys.executable,'../../skills/cinematic/gate.py','.','plan')
for file in ('tracer.h','letters'):assert S.sha(d/file)==S.sha(cache/file)
if sys.argv[1]=='lock':sys.exit()
exec((root/'experiment.py').read_text())
