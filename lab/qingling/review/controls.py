"""Small matched controls inside this set only. No cross-set certification."""
from pathlib import Path
import json,sys,subprocess as sp,hashlib
import numpy as np
from PIL import Image
sys.path.insert(0,str(Path.cwd()))
from shoot import d,take
width=448
update='--cup-only' in sys.argv
report=json.loads(Path('review/controls.json').read_text()) if update else {}
for i,t,flags in [(0,137,[0,8,16,2048]),(1,29,[0,1,1024]),(3,60,[0,1024,4096])]:
 if update and i!=3:continue
 key=f'shot{i}-{t:03}'
 rec=report[key]={}
 for mask in flags:
  cmd=take(i,t-1,t,width,mask)
  if i==3:cmd[0]=d/'optics'/'take'
  a=sp.check_output(cmd,cwd=d/'6')
  rgb=np.frombuffer(a,np.uint8).reshape(2,width//2,width,3)[-1]
  p=Path('review')/f'{key}-{mask}.webp'
  Image.fromarray(rgb).save(p,lossless=True)
  assert np.array_equal(rgb,np.asarray(Image.open(p)))
  if mask==0:ref=rgb.copy()
  diff=abs(rgb.astype('int16')-ref)
  rec[str(mask)]={'rgb8_MAE':round(float(diff.mean()),5),'fraction_over_4_of_255':round(float((diff.max(axis=2)>4).mean()),6),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()}
  if mask:assert diff.max()>4
  print(i,t,mask,rec[str(mask)],flush=True)
Path('review/controls.json').write_text(json.dumps(report,indent=2)+'\n')
