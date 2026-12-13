"""Verify stills only. Motion, audio, library and film approval are out of scope."""
import os,json,hashlib,subprocess
from pathlib import Path
from PIL import Image
import numpy as np
D=Path(os.environ.get('D','/tmp/lc9')).resolve()
subprocess.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
subprocess.run(['sha256sum','-c',str(Path('SHA256SUMS').resolve())],cwd=D/'site',check=True)
results={}
switches={}
for i,key in enumerate(['facade','lake','corner']):
 for ext,width in [('jpg',2400),('webp',1200)]:
  name=f'{key}.{ext}'
  assert name in (D/'site/index.html').read_text()
  with Image.open(D/'site'/name) as im:
   im.load()
   assert im.size==(width,width//2)
   if ext=='jpg':
    a=np.asarray(im,dtype='f')
    y=a@np.array([.2126,.7152,.0722])
    s=np.ptp(a,axis=2)/np.maximum(1,a.max(axis=2))
    results[key]=dict(meanHSV_S=round(float(s.mean()),4),yStd=round(float(y.std()),2),black=round(float((y<3).mean()),5),white=round(float((y>252).mean()),5))
    assert y.std()>20 and (y<3).mean()<.05 and (y>252).mean()<.05
 switches[i]={}
 for fx,tag in [(1,'r'),(2,'m')]:
  top=Image.open(D/f'{i}-0.ppm')
  low=Image.open(D/f'{i}-{fx}.ppm')
  err=np.abs(np.asarray(top,dtype='f')-np.asarray(low,dtype='f'))
  switches[i][tag]=[round(float(err.mean()),5),round(float((err.max(axis=2)>3).mean()),6)]
  assert err.mean()>0
  pair=Image.new('RGB',(800,800))
  pair.paste(top);pair.paste(low,(0,400))
  pair.save(f'review/{i:03}-{tag}.webp',quality=93)
for key,values in [('switches',switches),('stills',results)]:
 Path(f'review/{key}.json').write_text(json.dumps(values,indent=2)+'\n')
print('PASS three stills',results)
