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
   render('empty',0,1920,3)
   render('before',2,720,3)
   continue
  if len(sys.argv)>1:
   for i in [0,1,2,3,4,5,6]:render('t'+str(i),i,600 if i<2 else 225,2)
   break
  render('hero',0,cfg['width'],cfg['strata'])
  render('side',1,cfg['controlWidth'],cfg['controlStrata'])
  render('on',0,cfg['controlWidth'],cfg['controlStrata'])
  for key,mask in cfg['switches'].items():render(key,0,cfg['controlWidth'],cfg['controlStrata'],mask)
  for i in range(2,7):render('v'+str(i),i,720,3)
 if len(sys.argv)==1:Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
if len(sys.argv)==1:
 with open('review/fit.txt','w') as f:
  arrays=[]
  for loc in (0,1):
   r=sp.run([d/'lens',str(loc),'1','1','_','0','99'],check=True,capture_output=True)
   print(r.stderr.decode(),file=f)
   n=int(r.stderr.decode().split('n=')[1].split()[0])*3
   raw=np.frombuffer(r.stdout,np.float32).reshape(-1,3)
   arrays.append((raw[:n],raw[n:]))
  for j,delta in enumerate([[-.091,-.061,-.285],[-1.219,.2705,-.168]]):
   err=abs(arrays[1][j]-arrays[0][j]-delta).max()
   print(['basket','onions'][j],'maximum vertex difference in metres after translation',err,file=f)
   assert err<.00001
