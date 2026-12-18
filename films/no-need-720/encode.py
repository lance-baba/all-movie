from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',45,index=2)
subs=[(0,11,'家里有螺丝刀，'),(12,24,'买它干嘛？'),(25,47,'行，那我退了。'),
      (48,56,'哎，等会儿！'),(57,68,'我试一下。'),(121,138,'你不是说不用买吗？'),
      (142,154,'链接发我。'),(155,168,'干嘛呀？'),(170,184,'给我爸也买一个。'),
      (188,202,'你问过爸了吗？'),(206,221,'家里有螺丝刀，'),(222,238,'买它干嘛？')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','720x1280','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','192k','-c:v','libx264','-preset','veryfast','-crf','17','-g','48','-movflags','+faststart','film.mp4']
with sp.Popen([str(d/'movie'),*map(str,range(480))],cwd=d/'3',env=dict(os.environ,MOVIE_PIPE='1',SPP='16'),stdout=sp.PIPE) as render, sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(480):
  i=j//2
  assert render.stdout.readline()==b'P6\n' and render.stdout.readline()==b'720 1280\n' and render.stdout.readline()==b'255\n'
  im=Image.frombytes('RGB',(720,1280),render.stdout.read(720*1280*3))
  if j%12==0: print(j,flush=True)
  assert im.size==(720,1280)
  draw=ImageDraw.Draw(im)
  if j==300:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((360,1050),text,font=font,anchor='mm',fill='white',stroke_width=5,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
if render.returncode:raise SystemExit(render.returncode)
