"""Run from this directory, with D pointing to a clean absolute directory."""
import os,json,hashlib,subprocess as sp
from pathlib import Path
root=Path.cwd()
cfg=json.loads(Path('profile.json').read_text())
lib=(root/'../../lib/cinema').resolve()
d=Path(os.environ['D']).resolve()
wd=d/'6'
wd.mkdir(parents=True,exist_ok=True)
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def run(*args,cwd=wd,**kw):
 sp.run(list(map(str,args)),check=True,cwd=cwd,**kw)
dev=os.getenv('CONTACT')=='yes'
run('python',lib/'build.py',cwd=root)
run(d/'lens',6)
print('Geometry MiB',(wd/'mesh.bin').stat().st_size//2**20,flush=True)
run('node',lib/'bake.mjs')
run(d/'lens',6,0,24 if dev else cfg['directions'])
files=['mesh.bin','volume.bin','volume.cfg','direction.bin']
rec={k:sha(wd/k) for k in files}
shots={}
for i in [3,0,1,2,4]:
 key=['on','side','view2','view3','view4'][i]
 for cloud in [0,128]:
  shots['flat'+str(i) if cloud else key]=[cfg['controlWidth'],2 if dev else cfg['controlStrata'],i,cloud]
if not dev:
 shots["lamp"]=[cfg["controlWidth"],cfg["controlStrata"],2,cfg["lamp"]]
 for key,f in {**cfg['switches'],**cfg['extra']}.items():shots[key]=[cfg['controlWidth'],cfg['controlStrata'],0,f]
 for i in [0,3,4,1,2]:
  for cloud in [0,128]:
   shots['sky'+str(i) if cloud else 'hd'+str(i) if i else 'hero']=[1920 if i else cfg['width'],4 if i else cfg['strata'],i,cloud+(256 if i>=2 else 0)]
queue=''.join(' '.join(map(str,v))+' '+k+'.ppm\n' for k,v in shots.items())
run(d/'lens',6,1,1,text=True,input=queue)
for k in shots:rec[k]=sha(wd/(k+'.ppm'))
audit={'tracer':sha(d/'tracer.h'),'letters':sha(d/'letters'),'grid':sha(d/'grid.h'),'mountain':sha(d/'mountain.h'),'comparisons':{'lamp':'view2',**{'flat'+str(i):k for i,k in enumerate(['on','side','view2','view3','view4'])}},'sets':{'summit':rec},'queue':shots}
out=d/'draft.json' if dev else Path('review/render.json')
out.write_text(json.dumps(audit,indent=2)+'\n')
