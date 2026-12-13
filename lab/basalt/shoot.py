import json,hashlib,subprocess as sp,os,time
from pathlib import Path
root=Path.cwd()
d=Path(os.environ['D']).resolve()
cfg=json.loads(Path('profile.json').read_text())
sp.run(['python','../../lib/cinema/build.py'],check=True)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
audit={'tracer':sha(d/'tracer.h'),'letters':sha(d/'letters'),'sets':{}}
for name,id in cfg['sets'].items():
 wd=d/str(id)
 wd.mkdir(exist_ok=True)
 def run(*args):sp.run(list(map(str,args)),cwd=wd,check=True)
 def render(k,mask=0,offset=None):
  w,n=(cfg['width'],cfg['strata']) if k=='hero' else (cfg['altWidth'],cfg['altStrata']) if k.startswith('hd') else (cfg['controlWidth'],cfg['controlStrata'])
  p=wd/(k+'.ppm')
  print(name,k,w,n,flush=True)
  run(d/'lens',id,w,n,p,mask,*([] if offset==None else [offset]))
  rec[k]=sha(p)
 run(d/'lens',id)
 run('node',root/'../../lib/cinema/bake.mjs')
 run(d/'lens',id,0,cfg['directions'],0,0)
 rec=audit['sets'][name]={x:sha(wd/x) for x in ['volume.bin','mesh.bin','volume.cfg','direction.bin']}
 render('on')
 render('side',offset=1)
 for key,mask in cfg['switches'].items():render(key,mask)
 for key,mask in cfg['extra'].items():render(key,mask)
 render('hero')
 render('hdside',offset=1)
 render('hddetail',offset=2)
 Path('review/render.json').write_text(json.dumps(audit,indent=2)+'\n')
