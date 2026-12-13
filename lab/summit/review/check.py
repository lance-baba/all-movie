"""Check the ten photographic plates and every control against its exact capture."""
from pathlib import Path
import argparse,json,hashlib
from PIL import Image
import numpy as np
root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser()
parser.add_argument('--site',type=Path)
parser.add_argument('--bake',type=Path)
args=parser.parse_args()
def need(ok,label):
 if not ok:raise ValueError(label)
def sha(file):
 with file.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def read(f):return json.loads((root/f).read_text())
a=read('review/render.json')
r=a['sets']['summit']
m=read('review/metrics.json')['summit']
cfg=read('profile.json')
controls={}
for k,recipe in a['queue'].items():
 w,n,camera,flags=recipe
 if w!=960:continue
 file=root/'review'/('summit-'+k+'.webp')
 need(sha(file)==m['frames'][k],k)
 with Image.open(file) as im:
  raw=f'P6\n{w} {w//2}\n255\n'.encode()+im.convert('RGB').tobytes()
  need(im.size==(960,480) and hashlib.sha256(raw).hexdigest()==r[k],k+' image')
  controls[k]=np.asarray(im.convert('RGB'),dtype='f')
pairs={'lamp':('view2',512)}
for j,k in enumerate(['on','side','view2','view3','view4']):
 pairs['flat'+str(j)]=(k,128)
 w=1920 if j else 2560
 for sky in [0,128]:
  h='sky'+str(j) if sky else 'hd'+str(j) if j else 'hero'
  need(a['queue'][h]==[w,4 if j else 5,j,sky+(256 if j>=2 else 0)],h)
for k,v in {**cfg['switches'],**cfg['extra']}.items():pairs[k]=('on',v)
for k,(base,mask) in pairs.items():
 camera=a['queue'][base][2]
 need(a['queue'][base]==[960,3,camera,0] and a['queue'][k]==[960,3,camera,mask],k+' settings')
 diff=np.abs(controls[k]-controls[base])
 stats=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
 need(min(stats)>0 and np.allclose(m[k],stats),k+' response')
 print(k,base,round(stats[0],4))
need(len(controls)==17 and len(a['queue'])==27,'queue length')
print('PASS 17 lossless controls and 10 master recipes')
if args.bake:
 for k in ('mesh.bin','volume.cfg','volume.bin','direction.bin'):need(sha(args.bake/'6'/k)==r[k],k)
 for k in a['queue']:need(sha(args.bake/'6'/(k+'.ppm'))==r[k],k)
 for k in ('tracer','grid','mountain','letters'):need(sha(args.bake/(k if k=='letters' else k+'.h'))==a[k],k)
 print('PASS generated inputs and raw captures')
if args.site:
 lines=(root/'SHA256SUMS').read_text().splitlines()
 need(len(lines)==38,'site count')
 for line in lines:
  expect,name=line.split()
  f=args.site/name
  need(sha(f)==expect,name)
  if f.suffix not in ('.jpg','.webp'):continue
  key=f.stem.removesuffix('-cloud')
  w=(2560 if key=='platform' else 1920) if f.suffix=='.jpg' else 1280 if key in cfg['views'] else 960
  with Image.open(f) as im:
   im.load()
   need(im.size==(w,w//2),name)
 print('PASS 38 site files')
