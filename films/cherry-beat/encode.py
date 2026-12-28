from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',18,index=2)
subs=[(0,11,'熬个果酱，'),(12,36,'这一盆樱桃都得去核啊？'),(38,53,'我才抠完一颗。'),(54,63,'用这个，'),(70,80,'往下一按。'),(88,93,'嚯！'),(94,102,'核掉底下，'),(103,117,'果肉滚出来了！'),(171,178,'哎？'),(179,186,'没啦？'),(187,202,'刚才谁嫌多的？'),(204,215,'再来一盆！'),(216,233,'我刚按出节奏来。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(240):
  i=j
  im=Image.open(d/f'3/frames/{j:03d}.ppm')
  assert im.size==(270,480)
  draw=ImageDraw.Draw(im)
  if j==87:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:
    y=413 if i<69 or i>=118 else 450
    draw.text((135,y),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
