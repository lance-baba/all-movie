import subprocess as sp, json, numpy as np
from PIL import Image
from pathlib import Path
out=Image.new('RGB',(8*144,2*256))
r={}
for j,(file,w) in enumerate([('film.mp4',720),('phone.mp4',360)]):
 a=sp.check_output(['ffmpeg','-v','error','-i',file,'-vf',"select='between(n,198,205)'",'-vsync','0','-f','rawvideo','-pix_fmt','rgb24','-'])
 x=np.frombuffer(a,np.uint8).reshape((8,w*16//9,w,3))
 err=np.abs(np.diff(x.astype('i2'),axis=0))
 r[file]=dict(changed_pixels=(err.max(axis=3)>0).sum(axis=(1,2)).tolist(),mad=err.mean(axis=(1,2,3)).tolist())
 for i,img in enumerate(x):
  out.paste(Image.fromarray(img).resize((144,256)),(i*144,j*256))
out.save('review/hold.jpg',quality=95)
print(r)
Path('review/hold.json').write_text(json.dumps(r,indent=2)+'\n')
