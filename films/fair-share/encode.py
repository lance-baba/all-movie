from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',17,index=2)
subs=[(6,28,'分个草莓，还得上秤啊？'),(31,46,'上回分得不匀'),(47,64,'俩人差点吵起来'),(67,84,'咱俩啥时候吵过？'),(94,112,'谁说给咱俩的？'),(118,126,'爸！妈！'),(127,139,'一人二百克'),(140,151,'一克都不差！'),(154,164,'哎！'),(165,181,'她比我多一颗！'),(183,200,'你那颗大呀！'),(210,218,'下回'),(219,238,'我给你俩打成汁儿。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(240):
  i=j
  im=Image.open(d/f'3/frames/{j:03d}.ppm')
  assert im.size==(270,480)
  draw=ImageDraw.Draw(im)
  if j==94:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((135,55 if 86<=j<114 or 182<=j<206 else 395),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
