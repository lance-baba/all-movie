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
 for empty in (False,True):
  wd=d/(str(id)+('e' if empty else ''))
  wd.mkdir(exist_ok=True)
  env=dict(os.environ)
  if empty:env['EMPTY']='1'
  else:env.pop('EMPTY',None)
  def run(*args):sp.run(list(map(str,args)),cwd=wd,env=env,check=True)
  def render(k,cam,w,n,mask=0):
   p=wd/(k+'.ppm')
   print(name,k,w,n,flush=True)
   run(d/'lens',id,w,n,p,mask,cam)
   rec[k]=sha(p)
  run(d/'lens',id)
  run('node',root/'../../lib/cinema/bake.mjs')
  for x in ['volume.bin','mesh.bin','volume.cfg']:rec[('empty-' if empty else '')+x]=sha(wd/x)
  if empty:
   render('empty',0,2560,3)
   render('before',2,1080,3)
   continue
  if len(sys.argv)>1:
   for i in [0,1,2,3,4,5,6,7]:render('t'+str(i),i,600 if i<2 else 225,2)
   break
  render('hero',0,cfg['width'],cfg['strata'])
  env['EN']='1'
  render('en',0,2560,3)
  render('en2',2,1080,3)
  env.pop('EN')
  render('side',1,cfg['controlWidth'],cfg['controlStrata'])
  render('on',0,cfg['controlWidth'],cfg['controlStrata'])
  for key,mask in cfg['switches'].items():render(key,0,cfg['controlWidth'],cfg['controlStrata'],mask)
  for i in range(2,8):render('v'+str(i),i,1080,3)
 if len(sys.argv)==1:Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
if len(sys.argv)==1:
 with open('review/contact-mm.tsv','w') as f:
  for name,idx in cfg['sets'].items():
   sp.run([d/'lens',str(idx)],env=dict(os.environ,FIT="1"),stdout=f,check=True)
 from collections import Counter
 for i in cfg['sets'].values():
  row=Counter()
  for line in Path('review/contact-mm.tsv').read_text().splitlines():
   loc,tag,side,gap,hits=line.split()
   if int(loc)!=i:continue
   assert abs(float(gap))<.4 and int(hits)>0,(loc,tag,side,gap)
   row[tag]+=1
  assert row==dict(pad=8,bar=8,thumb=2,tyre=2,stand=2)
