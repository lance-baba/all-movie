from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',44,index=2)
subs=[(0,10,'装个葱花'),(11,28,'还得专门买个盒子？'),(31,48,'那你撒点儿我看看。'),(92,103,'底下这块板'),(104,122,'能把冻葱花摇散。'),(172,188,'我这个也有好处啊。'),(202,209,'撒多了'),(210,222,'还能夹回来。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','720x1280','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','192k','-c:v','libx264','-preset','veryfast','-crf','17','-g','48','-movflags','+faststart','film.mp4']
with sp.Popen([str(d/'movie'),*map(str,range(480))],cwd=d/'3',env=dict(os.environ,MOVIE_PIPE='1',SPP=os.environ.get('SPP','12')),stdout=sp.PIPE) as render, sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(480):
  i=j//2
  assert render.stdout.readline()==b'P6\n' and render.stdout.readline()==b'720 1280\n' and render.stdout.readline()==b'255\n'
  im=Image.frombytes('RGB',(720,1280),render.stdout.read(720*1280*3))
  if j%12==0: print(j,flush=True)
  assert im.size==(720,1280)
  draw=ImageDraw.Draw(im)
  if j==238:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((360,1056),text,font=font,anchor='mm',fill='white',stroke_width=5,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
if render.returncode:raise SystemExit(render.returncode)
