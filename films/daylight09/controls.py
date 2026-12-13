"""Measure the separate effects, using raw for both sides except temporal test."""
import os,json
from pathlib import Path
import numpy as np
from PIL import Image
D=Path(os.getenv('D','/tmp/d9'))
root=Path('review')
measures={}
def image(name):return Image.open(D/name).convert('RGB')
def signal(folder,id):
 x=np.stack([np.asarray(image(f'{folder}/{t:03}.ppm').convert('L').resize((640,320)),dtype='f') for t in range(id-5,id+6)])
 return float(np.mean(np.abs(np.diff(x,n=2,axis=0))))
for id,tags in [(31,'tr'),(151,'twr'),(271,'tw')]:
 row=measures[id]={}
 ref=image(f'single/{id:03}.ppm')
 for tag in tags:
  a,b=(image(f'rgb/{id:03}.ppm'),ref) if tag=='t' else (ref,image(f'alt/{id}-{tag}.ppm'))
  diff=np.abs(np.asarray(a,dtype='f')-np.asarray(b,dtype='f'))
  row[tag]=[round(float(diff.mean()),4),round(float((diff.max(axis=2)>3).mean()),5)]
  assert min(row[tag])>0
  pair=Image.new('RGB',(960,960))
  pair.paste(a.resize((960,480)))
  pair.paste(b.resize((960,480)),(0,480))
  pair.save(root/f'{id:03}-{tag}.webp',quality=91)
 row['secondDifferenceRawThenResolved']=[round(signal(k,id),3) for k in ['single','rgb']]
 print(id,row,flush=True)
(root/'switches.json').write_text(json.dumps(measures,indent=2)+'\n')
