from pathlib import Path
import subprocess as sp,os
from PIL import Image
d=Path(os.environ['D']).resolve()
Path('views').mkdir(exist_ok=True)
for name,cam,state in [('full',6,2),('stove',9,2),('sauce',9,3),('grease',9,0),('swipe',9,1),('sink',4,2),('prep',5,2),('coffee',8,2),('angle',1,2),('detail',3,1)]:
 p=d/'3'/(name+'.ppm')
 sp.run([str(d/'lens'),'3','1600','3',str(p),'0',str(cam),str(state)],cwd=d/'3',check=True)
 Image.open(p).save('views/'+name+'.jpg',quality=95,subsampling=0)
