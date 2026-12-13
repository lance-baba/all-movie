"""Keep the full-resolution plates separate from the raw, matched controls."""
from PIL import Image
import numpy as np
from pathlib import Path
import json,os,hashlib
p=json.loads(Path('profile.json').read_text())
audit=json.loads(Path('review/render.json').read_text())
rec=audit['sets']['summit']
d=Path(os.environ['D'])
web=d/'site'
web.mkdir(exist_ok=True)
review=Path('review')
def sha(f):
 return hashlib.sha256(f.read_bytes()).hexdigest()
def raw(k):
 f=d/'6'/(k+'.ppm')
 assert sha(f)==rec[k],k
 im=Image.open(f)
 w=audit['queue'][k][0] if k in audit['queue'] else p['controlWidth']
 assert im.size==(w,w//2) and im.mode=='RGB'
 return im
frames={}
data={'frames':frames}
for i,name in enumerate(p['views']):
 for state in ['sun','cloud']:
  k=('sky'+str(i)) if state=='cloud' else ('hd'+str(i) if i else 'hero')
  base=name if state=='sun' else name+'-cloud'
  im=raw(k)
  im.save(web/(base+'.jpg'),quality=96,subsampling=0,optimize=True)
  im.resize((1280,640),Image.Resampling.LANCZOS).save(web/(base+'.webp'),quality=91)
  if k=='hero':
   out=review/'summit-hero.webp'
   out.write_bytes((web/(base+'.webp')).read_bytes())
   frames[k]=sha(out)
base=np.asarray(raw('on'),dtype='f')
for k in [k for k,a in audit['queue'].items() if a[0]==p['controlWidth']]:
 im=raw(k)
 out=review/('summit-'+k+'.webp')
 im.save(out,lossless=True,method=3)
 assert Image.open(out).tobytes()==im.tobytes(),k
 frames[k]=sha(out)
 im.save(web/(k+'.webp'),quality=96,method=4)
 if k in p['switches'] or k in p['extra']:
  diff=np.abs(np.asarray(im,dtype='f')-base)
  data[k]=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
def dump(name,obj):
 (review/name).write_text(json.dumps(obj,indent=2)+'\n')
for k,v in audit['comparisons'].items():
 diff=np.abs(np.asarray(raw(k),dtype='f')-np.asarray(raw(v),dtype='f'))
 data[k]=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
dump('metrics.json',{'summit':data})
(web/'index.html').write_bytes(Path('index.html').read_bytes())
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f.name+'\n' for f in sorted(web.iterdir())))
dump('proof.json',{f:sha(Path(f)) for f in ['lock.json','review/render.json','review/metrics.json','SHA256SUMS']})
