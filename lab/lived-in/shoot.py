import numpy as np
import json,hashlib,subprocess as sp,os,sys
from pathlib import Path
root=Path.cwd()
d=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
sp.run(['python','../../lib/cinema/build.py'],check=True)
audit={'tracer':sha(d/'tracer.h'),'letters':sha(d/'letters'),'sets':{}}
for name,id in cfg['sets'].items():
 if len(sys.argv)>1 and str(id) not in sys.argv:continue
 rec=audit['sets'][name]={}
 wd=d/str(id)
 wd.mkdir(exist_ok=True)
 env=dict(os.environ)
 for key in ('FIT','EN','EMPTY','CLEAN'):env.pop(key,None)
 def run(*args):sp.run(list(map(str,args)),cwd=wd,env=env,check=True)
 def render(k,cam,w,n,mask=0):
  p=wd/(k+'.ppm')
  print(name,k,w,n,flush=True)
  run(d/'lens',id,w,n,p,mask,cam)
  rec[k]=sha(p)
 run(d/'lens',id)
 run('node',root/'../../lib/cinema/bake.mjs')
 for x in ['volume.bin','mesh.bin','volume.cfg']:rec[x]=sha(wd/x)
 if len(sys.argv)>1:
  render('test',0,758,2)
  render('close',15,288,2)
  continue
 render('hero',0,cfg['width'],cfg['strata'])
 render('side',1,cfg['controlWidth'],cfg['controlStrata'])
 render('on',0,cfg['controlWidth'],cfg['controlStrata'])
 for key,mask in cfg['switches'].items():render(key,0,cfg['controlWidth'],cfg['controlStrata'],mask)
 render('detail',15,900,3)
 Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
