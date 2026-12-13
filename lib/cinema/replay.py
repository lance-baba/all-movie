"""Independent static replay in a fresh cache from a trusted study directory."""
from pathlib import Path
import subprocess as sp,sys,os,json,tempfile,hashlib
import numpy as np
from PIL import Image
core=Path(__file__).resolve().parent
gate=core.parents[1]/'skills/cinematic/gate.py'
root=Path(sys.argv[1]).resolve()
sp.run([sys.executable,gate,root,'stills'],check=True)
cfg=json.loads((root/'profile.json').read_text())
rec=json.loads((root/'review/render.json').read_text())
def same(path,expected):
 if hashlib.sha256(path.read_bytes()).hexdigest()!=expected:raise ValueError('cache mismatch '+path.name)
with tempfile.TemporaryDirectory() as tmp:
 d=Path(tmp)
 sp.run([sys.executable,core/'build.py'],cwd=root,env={**os.environ,'D':tmp},check=True)
 same(d/'tracer.h',rec['tracer'])
 same(d/'letters',rec['letters'])
 for key,i in cfg['sets'].items():
  wd=d/str(i)
  wd.mkdir()
  sp.run([d/'lens',str(i)],cwd=wd,check=True)
  sp.run(['node',core/'bake.mjs'],cwd=wd,check=True)
  for f in ('volume.cfg','volume.bin','mesh.bin'):same(wd/f,rec['sets'][key][f])
  sp.run([d/'lens',str(i),str(cfg['controlWidth']),str(cfg['controlStrata']),'on.ppm','0'],cwd=wd,check=True)
  a=np.array(Image.open(wd/'on.ppm'),dtype='i')
  b=np.array(Image.open(root/'review'/(key+'-on.webp')),dtype='i')
  diff=abs(a-b)
  print(key,'mesh, grid and light bytes match. Differing pixels:',np.count_nonzero(diff.max(2)), 'max channel delta:',diff.max(),flush=True)
  if diff.max()>1 or np.mean(diff.max(2)>0)>.0001:raise ValueError('replay divergence')
