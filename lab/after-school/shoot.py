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
   render('empty',0,1552,3)
   continue
  if len(sys.argv)>1:
   for i in [0,2,3,4,5]:render('t'+str(i),i,600 if i==0 else 216,2)
   break
  render('hero',0,cfg['width'],cfg['strata'])
  render('side',1,cfg['controlWidth'],cfg['controlStrata'])
  render('on',0,cfg['controlWidth'],cfg['controlStrata'])
  for key,mask in cfg['switches'].items():render(key,0,cfg['controlWidth'],cfg['controlStrata'],mask)
  for i in range(2,6):render('v'+str(i),i,540,4)
 if len(sys.argv)==1:Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
