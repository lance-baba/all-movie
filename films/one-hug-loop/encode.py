from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',17,index=2)
subs=[(-11,5,'你又抱猫啦？'),(6,18,'就抱了一下。'),(66,82,'这不挺好使的吗？'),(84,94,'那这边呢？'),(95,107,'试试这个。'),(195,209,'别再抱了啊。'),(215,228,'就抱一下。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen([str(d/'movie'),'270',*map(str,range(324))],cwd=d/'stage',env=dict(os.environ,PIPE_RGB='1'),stdout=sp.PIPE) as render, sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(324):
  i=j-12
  im=Image.frombytes('RGB',(270,480),render.stdout.read(270*480*3))
  assert im.size==(270,480)
  draw=ImageDraw.Draw(im)
  if j==1:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((135,394),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
