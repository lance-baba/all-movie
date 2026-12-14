"""Read-only offline checks, including all off passes and shared code."""
import json,sys,hashlib
from pathlib import Path
from PIL import Image
import numpy as np
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def load(f):return json.loads(f.read_text())
def ppm(a):
 h,w=a.shape[:2]
 return hashlib.sha256(f'P6\n{w} {h}\n255\n'.encode()+a.tobytes()).hexdigest()
def check(r,name):
 root=r/'review'
 proof=load(root/'proof.json')
 for k,h in proof.items():assert sha(r/k)==h,k
 lock=load(r/'lock.json')
 assert sha(r/'sunpath.h')==lock['files']['sunpath.h']
 summary=load(root/'render.json')['sets'][name]
 assert summary['lock']==sha(r/'lock.json')
 metrics=load(root/'metrics.json')[name]
 cfg=load(r/'profile.json')
 jobs=load(r/'jobs.json')
 arrays={}
 for k,h in metrics['frames'].items():
  f=root/(name+'-'+k+'.webp')
  assert sha(f)==h
  a=np.array(Image.open(f))
  assert ppm(a)==summary[k] and a.shape==(jobs[k][0]//2,jobs[k][0],3)
  arrays[k]=a.astype('f')
 def comp(k,a,b):
  delta=np.abs(a-b)
  assert np.allclose(metrics[k],[delta.mean(),(delta.max(axis=2)>3).mean()]) and delta.max()>0
 for k,v in (cfg['switches']|cfg['extra']).items():
  assert jobs[k]==jobs['on'][:-1]+[v]
  comp(k,arrays['on'],arrays[k])
 assert jobs['off']==jobs['hero'][:-1]+[4096]
 def mobile(k):
  p=Image.open(root/(k+'-phone.webp'))
  assert np.array_equal(np.asarray(p),np.asarray(Image.fromarray(arrays[k].astype('uint8')).resize((390,195),Image.Resampling.LANCZOS)))
  return np.asarray(p,dtype='f')
 comp('mobile',mobile('hero'),mobile('off'))
 if name=='headland':
  t=load(root/'timecheck.json')
  assert t['lock']==summary['lock'] and len(t['seq'])==720
  assert np.allclose(np.abs(np.diff(np.array(t['seq'])[:,1:],axis=0)).max(axis=0),t['max_step'])
  for k,off in [('rain','weatherOff'),('clear','clearOff')]:
   assert jobs[off]==jobs[k][:-1]+[4096] and summary[k]==summary[off]
 print('PASS',name,metrics['mobile'])
 return summary['mesh.bin']
sea=Path(__file__).resolve().parents[1]
from measure import report
assert check(sea,'headland')==load(sea.parent/'sunbreak/review/render.json')['sets']['headland']['mesh.bin']
assert load(sea/'review/measure.json')==report()
iso=load(sea/'review/isolate.json')
assert iso['lock']==sha(sea/'lock.json') and len(iso['cases'])==4
for key in ['timecheck','isolate']:
 assert load(sea/('review/'+key+'.json'))['lock']==sha(sea/'lock.json')
if len(sys.argv)>1:
 for l in (sea/'SHA256SUMS').read_text().splitlines():
  h,f=l.split()
  assert sha(Path(sys.argv[1])/f)==h
 print('PASS page and images')
