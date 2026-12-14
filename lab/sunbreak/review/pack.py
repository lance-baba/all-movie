"""Run from lab/sunbreak after both shoots. Compare unencoded radiance outputs after the film curve."""
import numpy as np
from pathlib import Path
import os,json,hashlib,shutil
from PIL import Image
base=Path(os.environ['B'])
site=base/'site'
site.mkdir(exist_ok=True)
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def read(p):return json.loads(p.read_text())
def write(p,obj):p.write_text(json.dumps(obj,indent=2)+'\n')
def response(a,b):
 d=np.abs(a-b)
 return [float(d.mean()),float((d.max(axis=2)>3).mean())]
def phone(img):return img.resize((390,195),Image.Resampling.LANCZOS)
def review(scene,root,d,images):
 cfg=read(root/'profile.json')
 out=root/'review'
 jobs=read(root/'jobs.json')
 assert jobs==read(d/'jobs.json')
 cache=read(d/'bake.json')
 assert cache['lock']==sha(root/'lock.json') and cache['executable']==sha(d/'lens')
 idx=cfg['sets'][scene]
 shots=d/str(idx)
 for k in ('volume.cfg','volume.bin','direction.bin'):assert cache[k]==sha(shots/k)
 if (shots/'mesh.bin').exists():assert cache['mesh.bin']==sha(shots/'mesh.bin')
 rg=dict(cache)
 rec={k:sha(d/k) for k in ['letters','tracer.h']+(['grid.h','dolly.inc','diffuse.inc'] if idx==7 else [])}
 rec['tracer']=rec.pop('tracer.h')
 rec['sets']={scene:rg}
 row={'frames':{}}
 keys=cfg['switches']|cfg['extra']
 keep={'on','side','hero','off',*keys}
 if idx==5:keep.add('previous')
 pixels={}
 for key,params in jobs.items():
  p=shots/(key+'.ppm')
  rg[key]=sha(p)
  with Image.open(p) as im:
   assert im.size==(params[0],params[0]//2)
   if key in keep:
    w=out/f'{scene}-{key}.webp'
    im.save(w,lossless=True,method=4)
    row['frames'][key]=sha(w)
    with Image.open(w) as im2:assert np.array_equal(np.asarray(im2),np.asarray(im))
    if key in ('hero','off'):
     pix=phone(im)
     pix.save(out/f'{key}-phone.webp',lossless=True)
     pixels[key]=np.asarray(pix,dtype='f')
    else:pixels[key]=np.asarray(im,dtype='f')
   if key in images:
    im.save(site/(images[key]+'.jpg'),quality=94,subsampling=0,optimize=True)
 for key,flag in keys.items():
  assert jobs[key]==jobs['on'][:-1]+[flag]
  row[key]=response(pixels['on'],pixels[key])
  assert min(row[key])>0
 assert jobs['off']==jobs['hero'][:-1]+[4096]
 row['mobile']=response(pixels['hero'],pixels['off'])
 if idx==7:
  assert read(out/'timecheck.json')['lock']==cache['lock']
  for k,off in [('rain','weatherOff'),('clear','clearOff')]:
   assert jobs[off]==jobs[k][:-1]+[4096] and rg[k]==rg[off]
  assert sha(root/'sunpath.h')==sha(Path('../lightwell/sunpath.h'))
  assert sha(root/'sunpath.h')==read(Path('../lightwell/lock.json'))['files']['sunpath.h']
 print(scene,'shafts, unshadowed, mobile',row['shafts'],row['unshadowed'],row['mobile'])
 write(out/'render.json',rec)
 write(out/'metrics.json',{scene:row})
def pack():
 review('nave',Path('../lightwell'),base/'nave',dict(hero='cloister',off='cloister-off',previous='prior',unshadowed='atrium',nave='court'))
 review('headland',Path('.'),base/'light',dict(hero='light',off='light-off',unshadowed='full',rain='storm',mist='mist',sweep='break',breaking='sun',clear='clear',reverse='far',side='pier'))
 shutil.copy('index.html',site/'index.html')
 manifest=['index.html']+sorted([p.name for p in site.glob('*.jpg')])
 assert len(manifest)==16
 for root in [Path('.'),Path('../lightwell')]:
  (root/'SHA256SUMS').write_text(''.join(f'{sha(site/k)}  {k}\n' for k in manifest))
  files=['lock.json','review/render.json','review/metrics.json','SHA256SUMS','jobs.json','review/hero-phone.webp','review/off-phone.webp']
  if root==Path('.'):files+=['review/timecheck.json','index.html','review/previous.sha256']
  write(root/'review/proof.json',{k:sha(root/k) for k in files})
if __name__=='__main__':pack()
