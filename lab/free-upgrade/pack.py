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
for i,cams in enumerate([[2,3],[4],[5,11,6,7],[8,9],[10]]):
 rec=capture['sets'][list(p['sets'])[i]]
 for cam in cams:
  for lang in ('en','clean'):
   k=lang+str(cam)
   path=d/str(i)/(k+'.ppm')
   assert sha(path)==rec[k]
   im=Image.open(path)
   assert im.size==(1080,1920)
   f=Path('views')/(lang+str([2,3,4,5,11,6,7,8,9,10].index(cam)+1)+'.jpg')
   im.save(f,quality=93,subsampling=0,optimize=True)
   pictures.append(f)
   with Image.open(f) as saved:
    saved.load()
    assert saved.size==im.size
for n,name in [(0,'depot'),(2,'fruit')]:
 f=d/str(n)/'hero.ppm'
 assert sha(f)==capture['sets'][list(p['sets'])[n]]['hero']
 Image.open(f).save('places/'+name+'.jpg',quality=94,subsampling=0,optimize=True)
assert len(list(Path('places').glob('*.jpg')))==8
files=[Path('index.html'),*pictures,*sorted(Path('audio').glob('*.mp3')),*sorted(Path('subtitles').glob('*')),*sorted(Path('places').glob('*.jpg')),Path('editions.txt')]
assert len([f for f in files if f.suffix=='.mp3'])==10 and len(pictures)==20
assert all(f.is_file() for f in files)
with zipfile.ZipFile('free-upgrade.zip','w',zipfile.ZIP_DEFLATED) as z:
 for f in files:z.write(f)
with zipfile.ZipFile('free-upgrade.zip') as z:
 assert z.testzip() is None and len(z.namelist())==len(files) and all(z.read(str(f))==f.read_bytes() for f in files)
files.extend([Path('public.md'),Path('free-upgrade.zip')])
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+str(f)+'\n' for f in files))
inputs=['lock.json','review/render.json','review/metrics.json','SHA256SUMS']
(review/'proof.json').write_text(json.dumps({f:sha(Path(f)) for f in inputs},indent=2)+'\n')
