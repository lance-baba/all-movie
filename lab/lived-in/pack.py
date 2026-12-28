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
 rec=capture['sets'][name]
 for k in ['hero','detail','before']:
  if k=='before':
   src=Path('../free-upgrade/places')/(name+'.jpg')
   assert sha(src)==json.loads(Path('baseline.json').read_text())[name]
   dest=Path('views')/(name+'-before.jpg')
   dest.write_bytes(src.read_bytes())
  else:
   path=d/str(i)/(k+'.ppm')
   assert sha(path)==rec[k]
   dest=Path('views')/(name+'-'+k+'.jpg')
   Image.open(path).save(dest,quality=93,subsampling=0,optimize=True)
  with Image.open(dest) as im:
   im.load()
   assert im.size==((900,1600) if k=='detail' else (1920,960))
  pictures.append(dest)
files=[Path('index.html'),Path('notes.txt'),*pictures]
with zipfile.ZipFile('street-details.zip','w',zipfile.ZIP_DEFLATED) as z:
 for f in files:z.write(f)
with zipfile.ZipFile('street-details.zip') as z:
 assert z.testzip() is None and len(z.namelist())==len(files) and all(z.read(str(f))==f.read_bytes() for f in files)
files.extend([Path('public.md'),Path('street-details.zip')])
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+str(f)+'\n' for f in files))
inputs=['lock.json','review/render.json','review/metrics.json','SHA256SUMS']
(review/'proof.json').write_text(json.dumps({f:sha(Path(f)) for f in inputs},indent=2)+'\n')
