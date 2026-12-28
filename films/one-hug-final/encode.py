from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',46,index=2)
subs=[(-11,5,'你又抱猫啦？'),(6,18,'就抱了一下。'),(87,98,'试试这个。'),(195,209,'别再抱了啊。'),(215,228,'就抱一下。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','720x1280','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-maxrate','8M','-bufsize','8M','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen([str(d/'movie'),'720',*map(str,range(624))],cwd=d/'stage',env=dict(os.environ,PIPE_RGB='1'),stdout=sp.PIPE) as render, sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(624):
  i=j//2-(12 if j<168 else 0)
  im=Image.frombytes('RGB',(720,1280),render.stdout.read(720*1280*3))
  assert im.size==(720,1280)
  draw=ImageDraw.Draw(im)
  if j==3:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((360,1046),text,font=font,anchor='mm',fill='white',stroke_width=5,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
