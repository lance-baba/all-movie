from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',17,index=2)
subs=[(1,14,'就擦这一下。'),(47,66,'这墙……是白的？'),(101,113,'试试这个。'),(199,214,'可算擦完了。'),(216,230,'那这边呢？'),(234,251,'哎，你别开头！')]
# Burn in the approved subtitle cues at master resolution. Keep the raw plates untouched.
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','hqdn3d=3:2.5:3:2,scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(252):
  i=j
  im=Image.open(d/f'3/frames/{j:03d}.ppm')
  assert im.size==(270,480)
  draw=ImageDraw.Draw(im)
  if j==160:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((135,394),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
