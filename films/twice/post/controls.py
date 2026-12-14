from pathlib import Path
import json,os,subprocess as sp
from PIL import Image
import numpy as np
D=Path(os.environ['D'])
report={}
for sid,(name,shot,frame) in enumerate([('cup',0,0),('street',1,78),('gap',11,993)],1):
 record=report[name]={}
 for mask,label in enumerate(['on','reflection','surface','occlusion','bounce','air','lamps']):
  if (mask==5 and sid==1) or (mask==6 and sid!=3):continue
  arg=[str(D/'lens'),str(sid),str(shot),'560','3']
  if mask==0:
   sp.run(arg+['-1','0','0',str(D/'ref.ppm')],cwd=D/name,check=True)
   a=np.array(Image.open(D/'ref.ppm'),dtype=float)
   b=np.array(Image.open(f'../../lab/twice/review/{name}-on.webp'))
   record['still_MAE_8bit']=float(abs(a-b).mean())
  raw=sp.check_output(arg+[str(frame),str(frame),str(0 if mask==0 else 1<<(mask-1))],cwd=D/name)
  im=Image.frombytes('RGB',(560,280),raw)
  im.save(f'review/{frame:03d}-{label}.webp',lossless=True)
  if mask==0:base=np.array(im,dtype=float)
  else:
   diff=abs(base-np.array(im))
   record[label]=[round(diff.mean(),5),round((diff.max(2)>3).mean(),6)]
print(report)
Path('review/controls.json').write_text(json.dumps(report,indent=2)+'\n')
