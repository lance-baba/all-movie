from pathlib import Path as P
import numpy as np,json,sys,shutil,hashlib
from PIL import Image
d=P(sys.argv[1]);tr=d/'trials'
def save(p,x):p.write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
here=P(__file__).resolve().parent
plan=json.loads((here.parent/'profile.json').read_text())
result={};batch={}
for i,shot in enumerate(plan['shots']):
 src=tr/str(i)
 peak=shot['peak']
 folder=here/'shots'/str(i);folder.mkdir(parents=True,exist_ok=True)
 for name in ['record.json','review.json']:shutil.copyfile(src/name,folder/name)
 anchors={}
 for f in sorted(src.glob('[0-9]*.ppm')):
  anchors[f.stem]=sha(f)
  if f.stem==str(peak):Image.open(f).save(folder/'peak.webp',lossless=True)
 def values(m):return np.asarray(Image.open(src/f'control{m}.ppm'),dtype='f')
 on=values(-1);result[str(peak)]={}
 for k in [-1,1,2,4,8,16,32]+([128] if i<4 else []):
  if k!=-1:
   diff=np.abs(on-values(k));stats=[round(float(diff.mean()),8),float((diff.max(axis=2)>3).mean())]
   result[str(peak)][str(k)]=stats
   if k in [1,2,4,8]:assert min(stats)>0
  if peak in [231,517]:
   Image.open(src/f'control{k}.ppm').save(here/('%03d-%s.webp'%(peak,k if k!=-1 else 'on')),lossless=True)
 batch[i]=dict(anchors=anchors,pilot=sha(src/'pilot.mp4'),review=sha(folder/'review.json'),risk=peak)
for name in ['edit/rough.json','edl.json']:shutil.copyfile(tr/name,here/P(name).name)
save(here/'shots.json',batch)
save(here/'switches.json',result)
print('All shot responses verified')
