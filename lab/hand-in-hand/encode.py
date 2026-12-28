import os,json,subprocess as sp
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw,ImageFilter
import numpy as np
d=Path(os.environ['D'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',51,index=2)
subs=json.loads(Path('sub.json').read_text())
# Single-frame, edge-aware noise reduction for this quick pass. No temporal interpolation.
def denoise(im):
 x=np.asarray(im,dtype=np.float32)
 median=np.asarray(im.filter(ImageFilter.MedianFilter(3)),dtype=np.float32)
 dev=np.abs(median-x).mean(axis=2,keepdims=True)
 x=x+(median-x)*np.clip((dev-21)/53,0,.84)
 pads=np.pad(x,((2,2),(2,2),(0,0)),mode='reflect')
 y=x*1.5
 w=np.full((480,270,1),1.5,dtype='f')
 for i,j in [(0,1),(1,0),(1,1),(1,-1),(2,0),(0,2),(1,-2),(2,1),(1,2),(2,-1)]:
  for a in [-1,1]:
   b=pads[2+a*i:482+a*i,2+a*j:272+a*j]
   ds=(b-x)**2
   q=np.exp(-(ds[:,:,0]+ds[:,:,1]+ds[:,:,2])/(3*41*41)-(i*i+j*j)/5.4)[:,:,None]
   y+=b*q
   w+=q
 return Image.fromarray(np.rint(y/w).astype('uint8'))
def make(i):
 im=denoise(Image.open(d/'2'/f'{i:03}.ppm'))
 if i==17:im.save('cover.jpg',quality=95,subsampling=0)
 for a,b,text in subs:
  if a<=i<b:
   overlay=Image.new('RGBA',(810,120),(0,0,0,0))
   ImageDraw.Draw(overlay).text((405,57),text,font=font,anchor='mm',fill='#fffcf4',stroke_width=6,stroke_fill='#261b24')
   overlay=overlay.resize((270,40),Image.Resampling.LANCZOS)
   im.paste(overlay,(0,361),overlay)
 return im
if __name__=='__main__':
 cmd=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=7','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','fast','-crf','17','-g','12','-movflags','+faststart','film.mp4']
 with sp.Popen(cmd,stdin=sp.PIPE) as proc:
  import concurrent.futures as cf
  with cf.ThreadPoolExecutor(max_workers=3) as pool:
   for im in pool.map(make,range(264)):
    proc.stdin.write(im.tobytes())
 if proc.returncode:raise SystemExit(proc.returncode)
