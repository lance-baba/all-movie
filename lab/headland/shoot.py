"""Render the headland in an isolated, absolute D directory."""
import os,json,sys,subprocess as sp,hashlib
from pathlib import Path
d=Path(os.environ['D']).resolve()
dir7=d/'7'
lib=Path('../../lib/cinema').resolve()
dir7.mkdir(exist_ok=True,parents=True)
def run(*args,**kw):sp.run(list(map(str,args)),check=True,cwd=dir7,**kw)
def digest(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def build():sp.run(['python',lib/'build.py'],check=True)
def bake(n):
 run(d/'lens');run('node',lib/'bake.mjs');run(d/'lens',0,n)
def captures():
 cfg=json.loads(Path('profile.json').read_text())
 w=cfg['controlWidth']
 controls={'on':0,**cfg['switches'],**cfg['extra'],**dict.fromkeys(cfg['references'].values(),0)}
 shots={
 'hero':(cfg['width'],4,0,.5,28.15),'side':(w,3,6,.05,23.62),
 'storm':(1600,3,0,.5,4.16),
 'flash':(1600,3,0,.5,4.55),'firstlight':(1600,3,0,.5,21.45),
 'strike':(1280,3,2,.51,4.55),'ease':(1600,3,0,.5,16.2),
 'mist':(1600,3,0,.5,19.9),'break':(1600,3,0,.5,22.14),
 'lamp':(1280,3,1,.25,.336),'bridge':(1280,3,2,.63,4.84),
 'number':(1280,3,3,.63,7.79),'echo':(1280,3,4,.62,10.999),
 'water':(1280,3,5,.53,15.13),'chain':(1280,3,5,.035,13.14),
 'twin':(1600,3,6,.14,23.692),'wide':(1600,3,8,.51,28.523),
 'door':(1280,3,7,.16,6.25)}
 states={'on':(0,.5,28.15),'rainOn':(0,.5,4.16),'partOn':(0,.5,21.45),
         'flashOn':(0,.5,4.55),'pierOn':(2,.55,4.75)}
 for k in controls:
  ref=cfg['references'].get(k,k if k in states else 'on')
  shots[k]=(w,3,*states[ref])
 job=''.join(f'{width} {s} {cam} {u} {time} {controls.get(k,0)} {k}.ppm\n' for k,(width,s,cam,u,time) in shots.items())
 with (d/'captures.log').open('w') as log:run(d/'lens',1,input=job.encode(),stderr=log)
 (d/'jobs.txt').write_text(job)
if __name__=='__main__':
 sp.run(['python','../../skills/cinematic/gate.py','.','setup'],check=True)
 if sys.argv[1]=='bake':build();bake(96)
 if sys.argv[1]=='build':build()
 if sys.argv[1]=='stills':build();bake(96);captures()
