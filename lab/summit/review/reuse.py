"""Report the same six single-switch tests from two locked, geometrically independent sets."""
from pathlib import Path
import hashlib,json
import numpy as np
from PIL import Image
here=Path(__file__).resolve().parents[1]
def get(p):return json.loads(p.read_text())
def fingerprint(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def need(ok,why):
 if not ok:raise ValueError(why)
subjects=[(here.parent/'understory','nave'),(here,'summit')]
keys=('reflection','surface','occlusion','bounce','direction','mist')
meshes=set()
grids=set()
cores=set()
facts={}
for base,tag in subjects:
 cfg=get(base/'profile.json')
 proof=get(base/'review/proof.json')
 for k,h in proof.items():need(fingerprint(base/k)==h,'proof '+k)
 lock=get(base/'lock.json')
 cores.add(lock['core'])
 for k,h in lock['files'].items():need(fingerprint(base/k)==h,'dependency '+k)
 rec=get(base/'review/render.json')
 raw=rec['sets'][tag]
 meshes.add(raw['mesh.bin'])
 grids.add(raw['direction.bin'])
 metrics=get(base/'review/metrics.json')[tag]
 def image(k,flag):
  need(rec['queue'][k]==[960,3,0,flag],k+' settings')
  f=base/'review'/(tag+'-'+k+'.webp')
  need(fingerprint(f)==metrics['frames'][k],k+' WebP checksum')
  with Image.open(f) as im:
   a=np.array(im.convert('RGB'))
  need(hashlib.sha256(b'P6\n960 480\n255\n'+a.tobytes()).hexdigest()==raw[k],k+' decoded lossless pixels')
  return a.astype('f')
 row={}
 control=image('on',0)
 for k,flag in zip(keys,(1,2,4,8,32,16)):
  diff=np.abs(image(k,flag)-control)
  pair=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
  need(min(pair)>0 and np.allclose(metrics[k],pair),tag+' '+k)
  row[k]=pair
 facts[tag]=row
need(len(meshes)==len(grids)==2 and len(cores)==1,'independent sets sharing the same locked core')
print('mean absolute 8-bit change / fraction over three levels on any channel')
for k in keys:print(k,*['%.3f / %.1f%%'%(row[k][0],row[k][1]*100) for row in facts.values()])
print('PASS two independent still sets, same core hash, six tests per set')
