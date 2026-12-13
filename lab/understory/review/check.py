"""Extend the repository stills gate to every additional control and optional published image."""
from pathlib import Path
from PIL import Image
import argparse, hashlib, json
import numpy as np
root=Path(__file__).resolve().parent.parent
parser=argparse.ArgumentParser()
parser.add_argument('--site',type=Path,help='local directory containing the complete review page')
args=parser.parse_args()
def read(k):return json.loads((root/k).read_text())
def digest(f):
 with f.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()
def check(cond,name):
 if not cond:raise ValueError(name)
p=read('profile.json')
r=read('review/render.json')
hashes=r['sets']['nave']
pinned=read('../basalt/review/render.json')['sets']['nave']
for f,d in r['previousFields'].items():check(pinned[f]==d,f)
for k,v in {'before0':'on','before1':'side'}.items():check(hashes[k]==pinned[v],k)
spectra=read('review/metrics.json')['nave']['frames']
views=['on','side','view2','view3','view4','view5']
def control(k):
 f=root/'review'/('nave-'+k+'.webp')
 check(digest(f)==spectra[k],k+' file')
 a=np.asarray(Image.open(f).convert('RGB'),dtype='uint8')
 h,w,_=a.shape
 check((w,h)==(960,480),k+' dimensions')
 raw=f'P6\n{w} {h}\n255\n'.encode()+a.tobytes()
 check(hashlib.sha256(raw).hexdigest()==hashes[k],k+' PPM mismatch')
 return a.astype('f')
def distinct(a,b,tag):
 check(not np.array_equal(a,b),tag+' no response')
for i,k in enumerate(views):
 a=control(k)
 b=control('before'+str(i))
 check(r['queue'][k]==[960,3,i,0],k+' recipe')
 distinct(a,b,k)
 print(p['views'][i],round(float(np.abs(a-b).mean()),3))
 if i>=3:
  for prefix,mask in [('flat',128),('plain',2)]:
   name=prefix+str(i)
   check(r['queue'][name]==[960,3,i,mask],name+' recipe')
   distinct(a,control(name),name)
  for prefix,mask in [('cut',256),('soft',384)]:
   name=prefix+str(i)
   check(r['queue'][name]==[1600,5,i,mask],name+' recipe')
for k,f in {**p['switches'],**p['extra']}.items():
 check(r['queue'][k]==[960,3,0,f],k+' recipe')
 distinct(control(k),control('on'),k)
print('PASS 24 lossless controls, two historical renders and six macro recipes')
if args.site:
 site=args.site
 for line in (root/'SHA256SUMS').read_text().splitlines():
  sha,name=line.split()
  check(digest(site/name)==sha,name)
 for i,k in enumerate(p['views']):
  for suffix in (['','-cloud'] if i>=3 else ['']):
   for ext in ('.webp','.jpg'):
    f=site/(k+suffix+ext)
    w=1280 if ext=='.webp' else 1600 if i>=3 else 1920 if i else 2560
    with Image.open(f) as image:
     image.load();check(image.size==(w,w//2),str(f))
 print('PASS site files, 9 full frames and 9 mobile previews')
