"""Lossless same-camera, one-variable-at-a-time response checks."""
from pathlib import Path
import sys,os,subprocess as sp,json
import numpy as np
from PIL import Image
root=Path(sys.argv[1])
cases=[36,180,396,468,540,612]
evidence=Path('review');evidence.mkdir(exist_ok=True)
results={}
for fx in ('111','011','101','110','000'):
 sp.run([sys.executable,'draw.py',root,'800','fx'+fx,*map(str,cases)],env=dict(os.environ,FX=fx,LOSSLESS='1'),check=True)
for j in cases:
 def read(fx):
  return np.array(Image.open(root/f'fx{fx}'/f'{j:03}.png'),dtype=float)
 full=read('111')
 record={}
 for fx in ('011','101','110','000'):
  off=read(fx)
  d=abs(full-off)
  record[fx]=[round(float(d.mean()),4),round(float((d.max(axis=2)>3).mean()),4)]
  if (fx,j) in [('011',180),('011',396),('101',36),('101',612),('110',180),('110',468)]:
   assert d.mean()>.02 and np.any(d>3)
   pair=np.vstack([full,off])
   Image.fromarray(pair.astype('uint8')).save(evidence/f'{j:03}-{fx}.webp',quality=91)
 results[j]=record
print(results)
(evidence/'switches.json').write_text(json.dumps(results,indent=2)+'\n')
