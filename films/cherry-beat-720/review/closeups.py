import subprocess as sp
import os
from pathlib import Path
import numpy as np
from PIL import Image
b=Path(os.environ['B'])
indices=[16, 164, 175, 212, 164,165,166,215,216,217,218]
lookup=sorted(set(indices))
expr='+'.join('eq(n\\,%s)'%k for k in lookup)
frames=sp.check_output(['ffmpeg','-v','error','-i','film.mp4','-vf','select='+expr,'-vsync','0','-pix_fmt','rgb24','-f','rawvideo','-'])
rgb=np.frombuffer(frames,dtype=np.uint8).reshape(len(lookup),1280,720,3)
for tag,w,h,lst,boxes in [
 ('triple',360,240,indices[:4],[(68,350),(106,202),(209,401),(52,40)]),
 ('grip',400,174,indices[4:],[(85,265),(85,258),(85,246)]+[(0,0)]*4)]:
 cols=3 if tag=='triple' else 2
 out=Image.new('RGB',(w*cols,len(lst)*h))
 for j,(k,(x,y)) in enumerate(zip(lst,boxes)):
  frame=f'frames/{k:03d}.ppm'
  pics=[Image.open(b/'3'/frame),Image.fromarray(rgb[lookup.index(k)])]
  if cols==3:pics.append(Image.open(b/'ref'/frame))
  for i,pic in enumerate(pics):
   out.paste(pic.crop((x,y,x+w,y+h)),(i*w,j*h))
 out.save('review/'+tag+'.png')
