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
  w=p['width' if k=='hero' else 'altWidth' if k.startswith('hd') else 'controlWidth']
  assert im.size==(w,w//2) and im.mode=='RGB'
  return im
 master=raw('hero')
 master.save(web/(name+'.jpg'),quality=96,subsampling=0,optimize=True)
 master.resize((1280,640),Image.Resampling.LANCZOS).save(web/(name+'.webp'),quality=90)
 for key in ['hdside','hddetail']:
  im=raw(key)
  suffix=name+"-"+key
  im.save(web/(suffix+'.jpg'),quality=96,subsampling=0,optimize=True)
  im.resize((1280,640),Image.Resampling.LANCZOS).save(web/(suffix+'.webp'),quality=90)
 data['frames']={}
 for k in ['hero','side','on',*p['switches'],*p['extra']]:
  im=raw(k)
  if k=='hero': im=im.resize((1280,640),Image.Resampling.LANCZOS)
  evidence=Path('review')/f'{name}-{k}.webp'
  if k=='hero':evidence.write_bytes((web/(name+'.webp')).read_bytes())
  else:
   im.save(evidence,lossless=True,method=3)
   im.save(web/evidence.name,quality=95)
  data['frames'][k]=sha(evidence)
  if k=='on':base=np.array(im,dtype='f')
  if k in p['switches'] or k in p['extra']:
   v=np.abs(base-np.array(im,dtype='f'))
   data[k]=[float(v.mean()),float((v.max(axis=2)>3).mean())]
 for suffix in ['jpg','webp']:
  with Image.open(web/(name+'.'+suffix)) as im:
   im.load()
   assert im.width==(p['width'] if suffix=='jpg' else 1280)
 print(name,{k:v for k,v in data.items() if k!='frames'})
review=Path('review')
(review/'metrics.json').write_text(json.dumps(results,indent=2)+'\n')
(web/'index.html').write_bytes(Path('index.html').read_bytes())
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f.name+'\n' for f in sorted(web.iterdir()) if f.suffix!='.mp4'))
inputs=['lock.json','review/render.json','review/metrics.json','SHA256SUMS']
(review/'proof.json').write_text(json.dumps({f:sha(Path(f)) for f in inputs},indent=2)+'\n')
