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
 cams=[[2,3],[4],[5,6,7],[8,9],[10]][id]
 if len(sys.argv)>1:
  for i in [0,*cams]:render('t'+str(i),i,520 if i==0 else 288,2)
  continue
 render('hero',0,cfg['width'],cfg['strata'])
 render('side',1,cfg['controlWidth'],cfg['controlStrata'])
 render('on',0,cfg['controlWidth'],cfg['controlStrata'])
 for key,mask in cfg['switches'].items():render(key,0,cfg['controlWidth'],cfg['controlStrata'],mask)
 for i in cams:
  for lang in ['zh','en','clean']:
   if lang!='zh':env[lang.upper()]='1'
   render(lang+str(i),i,1080,3)
   env.pop(lang.upper(),None)
 Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
