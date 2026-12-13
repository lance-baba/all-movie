from pathlib import Path
import subprocess as sp,numpy as np,os,json
from PIL import Image
d=Path(os.environ['D'])
cfg=json.loads(Path('profile.json').read_text())
data={}
for f in cfg['samples']['surface']:
 shot,lo=next((i,a) for i,(a,b) in enumerate(cfg['cuts'],1) if a<=int(f)<=b)
 t=int(f)-lo
 data[f]={}
 for mask,code in [(0,''),(1,'m'),(2,'l'),(4,'t')]:
  a=np.frombuffer(sp.check_output(['./film',str(shot),str(shot),'720','1',str(mask),str(t-8),str(t)],cwd=d),np.uint8).reshape(9,360,720,3)[-1]
  if not mask:ref=a;continue
  delta=np.abs(ref.astype(float)-a)
  data[f][code]=[float(delta.mean()),float(np.mean(delta.max(axis=-1)>3))]
  Image.fromarray(np.concatenate((ref,a))).save('review/%03d-%s.webp'%(int(f),code),quality=93)
Path('review/switches.json').write_text(json.dumps(data,indent=2)+'\n')
