from pathlib import Path
from PIL import Image
import subprocess as sp,os
d=Path(os.environ['D']).resolve()
out=Path('views')
out.mkdir(exist_ok=True)
for key,cam,w,n in [('reverse',2,2048,3),('entrance',4,2048,3),('window',3,2048,3),('coffee',5,2048,3),('party',6,2048,3),('sofa',1,2048,3),('screen',10,2048,3),('sphere',7,4096,2)]:
 wd=d/'3'
 if cam==6:
  wd=d/'event'
  wd.mkdir(exist_ok=True)
  sp.run([d/'lens','3','0','0','bake','0','6'],cwd=wd,check=True)
  sp.run(['node',Path('../../lib/cinema/bake.mjs').resolve()],cwd=wd,check=True)
 path=wd/(key+'.ppm')
 sp.run([d/'lens','3',str(w),str(n),path,'0',str(cam)],cwd=wd,check=True)
 Image.open(path).save(out/(key+'.jpg'),quality=94,subsampling=0,optimize=True)
 print(key,flush=True)
