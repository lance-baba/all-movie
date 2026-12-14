"""Pack the original renders, without resizing any control."""
import os,json,hashlib,shutil
from pathlib import Path
import numpy as np
from PIL import Image
d=Path(os.environ['D']).resolve()
seven=d/'7'
site=d/'stills'
site.mkdir(exist_ok=True)
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def write(name,x):Path('review/'+name+'.json').write_text(json.dumps(x,indent=2)+'\n')
def pack():
 cfg=json.loads(Path('profile.json').read_text())
 rec={k:sha(seven/k) for k in ('mesh.bin','volume.bin','direction.bin','volume.cfg')}
 render={k:sha(d/k) for k in ('letters','tracer.h','grid.h','diffuse.inc','dolly.inc')}
 render['tracer']=render.pop('tracer.h')
 render['sets']={'headland':rec}
 row={'frames':{}}
 keys='hero side on rainOn'.split()+list(cfg['switches'])+list(cfg['extra'])
 pix={}
 for k in keys:
  p=seven/(k+'.ppm')
  rec[k]=sha(p)
  frame=Path(f'review/headland-{k}.webp')
  with Image.open(p) as im:
   im.save(frame,lossless=True,exact=True,method=4)
   pix[k]=np.array(im,dtype='f')
  with Image.open(frame) as im:assert np.array_equal(pix[k],np.asarray(im))
  row['frames'][k]=sha(frame)
 for k in [*cfg['switches'],*cfg['extra']]:
  delta=np.abs(pix[k]-pix['rainOn' if k=='rain' else 'on'])
  row[k]=[float(delta.mean()),float((delta.max(axis=2)>3).mean())]
  print(k,*(round(x,4) for x in row[k]))
 write('render',render)
 write('metrics',{'headland':row})
 shutil.copy(d/'jobs.txt','review/jobs.txt')
 files=['index.html']
 shutil.copy('index.html',site/'index.html')
 for k in 'hero storm ease mist break lamp bridge number echo chain water twin wide door'.split():
  with Image.open(seven/(k+'.ppm')) as im:
   im.save(site/(k+'.jpg'),quality=94,subsampling=0,optimize=True)
   files.append(k+'.jpg')
   if k in ['hero','storm']:
    im.thumbnail((390,195),Image.Resampling.LANCZOS)
    im.save(f'review/{k}-phone.webp',lossless=True)
 Path('SHA256SUMS').write_text(''.join(f'{sha(site/k)}  {k}\n' for k in files))
 write('proof',{k:sha(k) for k in ['lock.json','review/render.json','review/metrics.json','SHA256SUMS','review/jobs.txt']})
if __name__=='__main__':pack()
