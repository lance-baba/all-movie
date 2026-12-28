"""Lossless controls for rejection tests. Device previews and full JPEGs from raw output."""
from PIL import Image
from pathlib import Path
import os,hashlib,json
import numpy as np
d=Path(os.environ['D'])
web=d/'site'
web.mkdir(exist_ok=True)
p=json.load(open('profile.json'))
capture=json.load(open('review/render.json'))
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
results={}
for name,i in p['sets'].items():
 rec=capture['sets'][name]
 data=results[name]={}
 def raw(k):
  f=d/str(i)/(k+'.ppm')
  assert sha(f)==rec[k]
  im=Image.open(f)
  w=p['width' if k=='hero' else 'controlWidth']
  assert im.size==(w,w//2) and im.mode=='RGB'
  return im
 master=raw('hero')
 master.save(web/(name+'.jpg'),quality=96,subsampling=0,optimize=True)
 master.resize((1280,640),Image.Resampling.LANCZOS).save(web/(name+'.webp'),quality=90)
 data['frames']={}
 for k in ['hero','side','on',*p['switches']]:
  im=raw(k)
  if k=='hero': im=im.resize((1280,640),Image.Resampling.LANCZOS)
  evidence=Path('review')/f'{name}-{k}.webp'
  if k=='hero':evidence.write_bytes((web/(name+'.webp')).read_bytes())
  else:
   im.save(evidence,lossless=True,method=3)
   im.save(web/evidence.name,quality=91)
  data['frames'][k]=sha(evidence)
  if k=='on':base=np.array(im,dtype='f')
  if k in p['switches']:
   v=np.abs(base-np.array(im,dtype='f'))
   data[k]=[float(v.mean()),float((v.max(axis=2)>3).mean())]
 for suffix in ['jpg','webp']:
  with Image.open(web/(name+'.'+suffix)) as im:
   im.load()
   assert im.width==(p['width'] if suffix=='jpg' else 1280)
 print(name,{k:v for k,v in data.items() if k!='frames'})
review=Path('review')
(review/'metrics.json').write_text(json.dumps(results,indent=2)+'\n')
import zipfile
pictures=[]
for name,i in p['sets'].items():
 for k in ('hero','en','en2','empty','v2','v3','v4','v5','v6','v7','before'):
  path=d/(str(i)+('e' if k in ('empty','before') else ''))/(k+'.ppm')
  assert sha(path)==capture['sets'][name][k]
  im=Image.open(path)
  assert im.size==({'en':(2560,1280),'hero':(2560,1280),'empty':(2560,1280)}.get(k,(1080,1920)))
  f=Path('views')/(name+'-'+k+'.jpg')
  im.save(f,quality=95,subsampling=0,optimize=True)
  pictures.append(f)
with zipfile.ZipFile('corner.zip','w',zipfile.ZIP_STORED) as z:
 for f in pictures:z.write(f,f.name)
with zipfile.ZipFile('corner.zip') as z:
 assert z.testzip() is None and len(z.namelist())==22 and all(z.read(f.name)==f.read_bytes() for f in pictures)
files=[Path('index.html'),Path('public.md'),Path('corner.zip'),*pictures]
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+str(f)+'\n' for f in files))
inputs=['lock.json','review/render.json','review/metrics.json','SHA256SUMS']
(review/'proof.json').write_text(json.dumps({f:sha(Path(f)) for f in inputs},indent=2)+'\n')
