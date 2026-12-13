"""Separate technical still evidence from explicit visual approval and motion."""
from pathlib import Path
import hashlib,json,sys
here=Path(__file__).resolve().parent
repo=here.parents[1]
sys.path.insert(0,str(repo/'lib/cinema'))
from verify import verify,digest
def need(condition,why):
 if not condition:raise ValueError(why)
def load(path):
 return json.loads(path.read_text())
def legacy(root):
 return any((root/'lock.json').resolve()==repo/name and digest(root/'lock.json')==sha for sha,name in (line.split() for line in (here/'legacy.sha256').read_text().splitlines()))
def pinned(root):
 lock=load(root/'lock.json')
 cfg=load(root/'profile.json')
 files=lock['files']
 need(lock['engine']==cfg['engine']=='cinema-08-09','core declaration')
 need(lock['core']==digest(repo/'lib/cinema/core.json'),'core hash')
 for key in ['profile.json','WORKSHEET.md','main.cpp','shoot.py']:
  need(key in files,'unlocked '+key)
 for f,h in files.items():
  need(h==digest(root/f),'changed '+f)
 for p in root.iterdir():
  if p.suffix in ('.h','.cpp','.hpp','.py','.mjs','.js','.glsl'):
   need(p.name in files,'unlocked '+p.name)
 return cfg,verify()
def evidence(root,approve=False):
 from PIL import Image
 import numpy as np
 cfg,core=pinned(root)
 need(cfg['media']=='stills','missing still study')
 check=load(root/'review/proof.json')
 for f in ['lock.json','review/render.json','review/metrics.json','SHA256SUMS']:
  need(check[f]==digest(root/f),'stale '+f)
 need((root/'REVIEW.md').stat().st_size>0,'no review')
 render=load(root/'review/render.json')
 need(render['tracer']==core['tracer'],'shader not pinned')
 data=load(root/'review/metrics.json')
 need(cfg['switches']==dict(reflection=1,surface=2,occlusion=4,bounce=8),'missing switch')
 need(cfg['sets'] and cfg['width']>=cfg['controlWidth'],'bad size')
 seen=set()
 for name in cfg['sets']:
  rec=render['sets'][name]
  need(rec['mesh.bin'] not in seen and len(rec['volume.bin'])==64,'duplicate mesh or missing volume')
  seen.add(rec['mesh.bin'])
  row=data[name]
  def read(k):
   p=root/'review'/f'{name}-{k}.webp'
   need(row['frames'][k]==digest(p),'changed '+p.name)
   with Image.open(p) as im:
    if k!='hero':need(im.size==(cfg['controlWidth'],cfg['controlWidth']//2),'wrong dimensions')
    return np.array(im.convert('RGB'),dtype='f')
  read('hero')
  base=read('on')
  need(not np.array_equal(read('side'),base),'duplicate view')
  for k in cfg['switches']:
   a=read(k)
   # Match lossless controls to the original raw capture.
   for key,b in [(k,a),('on',base)]:
    hdr=f'P6\n{b.shape[1]} {b.shape[0]}\n255\n'.encode()
    need(hashlib.sha256(hdr+b.astype('uint8').tobytes()).hexdigest()==rec[key],'unrelated control')
   diff=np.abs(a-base)
   values=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
   need(min(values)>0 and np.allclose(row[k],values),'zero or incorrect response '+k)
  if approve:
   need((root/'review/approval.json').is_file(),'awaiting art review')
   approval=load(root/'review/approval.json')
   need(approval['proof']==digest(root/'review/proof.json'),'stale signoff')
   r=approval['sets'][name]
   need(r['passed'] is True and r['reviewer'].strip() and r['feedback'].strip(),'art not approved '+name)
   for key in ('scale','surface','lighting','composition','realism'):
    need(r[key] is True,'visual veto '+name+' '+key)
 return cfg
def before_motion(root):
 cfg,_=pinned(root)
 need(cfg.get("media")!="stills","still study cannot authorize a film")
 film=load(root/'lock.json')
 parent=(root/cfg['study']).resolve()
 need(film['proof']==digest(parent/'review/proof.json'),'unbound still approval')
 raw=evidence(parent,True)
 need(cfg['sets']==raw['sets'],'changed sets')
 need('camera.cpp' in film['files'] and 'resolve.cpp' in film['files'],'unlocked motion pipeline')
 for f in load(parent/'lock.json')['files']:
  if f.endswith(('.h','.hpp','.glsl')) or f=='letters.py':
   need(film['files'].get(f)==digest(parent/f),'changed set or material '+f)
