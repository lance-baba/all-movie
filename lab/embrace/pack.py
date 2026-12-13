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

# Device image is taken before resampling or JPEG compression.
master=Image.open(d/'3/hero.ppm')
assert master.size==(2560,1280)
Path('wide.jpg').write_bytes((web/'suite.jpg').read_bytes())
master.crop((806,0,1526,1280)).save('portrait.jpg',quality=96,subsampling=0,optimize=True)
Path('contact.jpg').write_bytes((web/'wool.jpg').read_bytes())
vertical=Image.open(d/'5/vertical.ppm')
assert vertical.size==(2560,1280)
vertical.crop((920,0,1640,1280)).save('grip.jpg',quality=96,subsampling=0,optimize=True)
bond=Image.open(d/'3/embrace.ppm')
assert bond.size==(2560,1280)
bond.crop((920,0,1640,1280)).save('bond.jpg',quality=96,subsampling=0,optimize=True)
bond.resize((1600,800),Image.Resampling.LANCZOS).save('medium.jpg',quality=95,subsampling=0,optimize=True)
# Same focal length, same window and same 9:16 gate across two versions.
old=Image.open('../bridal/portrait.jpg')
comparison=Image.new('RGB',(1092,960),'#161311')
for i,im in enumerate([old,master.crop((806,0,1526,1280))]):
 comparison.paste(im.resize((540,960),Image.Resampling.LANCZOS),(552*i,0))
comparison.save('compare.jpg',quality=95,subsampling=0,optimize=True)
outputs=[Path(n+'.jpg') for n in ['wide','portrait','bond','grip','contact','medium','compare']]+sorted(review.glob('*.webp'))
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+str(f)+'\n' for f in outputs))
inputs=['lock.json','review/render.json','review/metrics.json','SHA256SUMS']
(review/'proof.json').write_text(json.dumps({f:sha(Path(f)) for f in inputs},indent=2)+'\n')
