"""Compare the original cherry and hand close-ups at the same times and light."""
import numpy as np,subprocess as sp,os,json,shutil
from pathlib import Path
from PIL import Image
d=Path(os.environ['B'])
ref=d/'ref'
(ref/'frames').mkdir(parents=True,exist_ok=True)
shutil.copy(d/'3/volume.bin',ref/'volume.bin')
indices=[16,164,175,212]
env=dict(os.environ,SPP='48',OMP_NUM_THREADS='2')
sp.run(['nice','-n','10','../movie',*map(str,indices)],env=env,cwd=ref,check=True)
out=Image.new('RGB',(800,1200))
values={}
for j,(k,rect) in enumerate(zip(indices,[(100,335),(74,193),(195,405),(140,0)])):
 pair=[Image.open(p/f'frames/{k:03d}.ppm') for p in (d/'3',ref)]
 err=np.asarray(pair[0],dtype='f')-np.asarray(pair[1],dtype='f')
 x,y=rect
 values[k]=dict(rmse=float(np.sqrt(np.mean(err**2))),crop_rmse=float(np.sqrt(np.mean(err[y:y+300,x:x+400]**2))),crop_xy=rect)
 for i,im in enumerate(pair):
  out.paste(im.crop((x,y,x+400,y+300)),(i*400,j*300))
print(values)
out.save('review/lighting.jpg',quality=96,subsampling=0)
Path('review/lighting.json').write_text(json.dumps(dict(samples=[10,48],crop=[400,300],frames=values),indent=2)+'\n')
