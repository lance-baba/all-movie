"""Bind the first study to the same view, sampling, geometry and local weather proof."""
from pathlib import Path
import hashlib,json,subprocess as sp,os
from PIL import Image
import numpy as np
d=Path(os.environ['D']).resolve()
base='589f3c5'
def old(path):
 return sp.check_output(['git','show',f'{base}:lab/headland/{path}'])
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def parse(jobs):
 return {r[-1]:r[:-1] for r in map(str.split,jobs.decode().splitlines())}
def load(p):return json.loads(Path(p).read_text())
def manifest(text):return {k:v for v,k in map(str.split,text.splitlines())}
def comparable():
 original=json.loads(old('review/render.json'))
 now=load('review/render.json')
 assert Path('review/first.sha256').read_bytes()==old('SHA256SUMS')
 assert Path('camera.h').read_bytes()==old('camera.h')
 for k in ['tracer','letters','grid.h','diffuse.inc','dolly.inc']:assert original[k]==now[k],k
 for k in ['volume.bin','volume.cfg']:
  assert original['sets']['headland'][k]==now['sets']['headland'][k],k
 for k in ['coast.h','tower.h','main.cpp','letters.py']:
  assert Path(k).read_bytes()==old(k)
 diff=load('review/rebake.json')
 assert diff['reference']==base
 for k in ['mesh.bin','direction.bin']:
  assert diff['cache_sha256'][k]==[doc['sets']['headland'][k] for doc in [original,now]]
  assert sha(d/'7'/k)==now['sets']['headland'][k]
 assert diff['max_material']==0 and diff['vertices']==6871863
 assert diff['max_projected_px']<5 and diff['probe_mean_absolute']<1e-6
 jobs=parse(Path('review/jobs.txt').read_bytes())
 before=parse(old('review/jobs.txt'))
 pair={}
 for k in ['storm','ease','mist','break','hero']:
  f=k+'.ppm'
  assert before[f]==jobs[f],k
  assert sha(d/'7'/f)==now['sets']['headland'][k]
  with Image.open(d/'7'/f) as im:
   # A matched crop in the right hand part of the sky for clipping checks.
   rgb=np.asarray(im,dtype='f')
   h,w=rgb.shape[:2]
   roi=rgb[:int(h*.55),int(w*.51):]
   pair[k]=dict(width=w,time=float(jobs[f][4]),sky_rgb_all_255_fraction=round(float((roi.min(axis=-1)>=255).mean()),7))
   assert pair[k]['sky_rgb_all_255_fraction']<.013
 for k,v in manifest(Path('SHA256SUMS').read_text()).items():assert sha(d/'weather'/k)==v
 assert load('review/sun.json')['lock']==sha(Path('lock.json'))
 for k,v in load('review/proof.json').items():assert sha(Path(k))==v,k
 cfg=load('profile.json')
 signals=load('review/metrics.json')['headland']
 for key,bits in (cfg['switches']|cfg['extra']).items():
  other=cfg['references'].get(key,'on')
  shot=jobs[key+'.ppm']
  assert jobs[other+'.ppm'][:-1]==shot[:-1] and int(shot[-1])==bits
  def frame(k):
   p=Path('review/headland-'+k+'.webp')
   assert sha(p)==signals['frames'][k]
   im=Image.open(p).convert('RGB')
   hdr=f'P6\n{im.width} {im.height}\n255\n'.encode()
   assert hashlib.sha256(hdr+im.tobytes()).hexdigest()==now['sets']['headland'][k]
   return np.asarray(im,dtype='f')
  delta=np.abs(frame(key)-frame(other))
  assert np.allclose(signals[key],[delta.mean(),(delta.max(axis=2)>3).mean()]) and delta.max()>0
 report={'reference':base,'shared_inputs':['camera.h','tracer','grid.h','diffuse.inc','dolly.inc','coast.h','tower.h','main.cpp','letters.py','volume.bin','volume.cfg','letters'],'independent_rebake':sha(Path('review/rebake.json')),'matches':pair}
 print(report)
 Path('review/comparison.json').write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':comparable()
