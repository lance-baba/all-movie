from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',44,index=2)
subs=[(0,11,'熬个果酱，'),(12,36,'这一盆樱桃都得去核啊？'),(38,53,'我才抠完一颗。'),(54,63,'用这个，'),(70,80,'往下一按。'),(88,93,'嚯！'),(94,102,'核掉底下，'),(103,117,'果肉滚出来了！'),(171,178,'哎？'),(179,186,'没啦？'),(187,202,'刚才谁嫌多的？'),(204,215,'再来一盆！'),(216,233,'我刚按出节奏来。')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','720x1280','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','192k','-c:v','libx264','-preset','fast','-crf','16','-g','48','-movflags','+faststart','film.mp4']
import sys
rawdir=d/'3'/'frames'
records={0,12,16,19,24,32,53,84,125,141,154,158,160,162,164,165,166,168,169,170,172,174,175,176,178,180,181,182,183,190,209,212,215,216,217,218,221,230,250,277,280,297,316,330,340,348,381,418,460,475}
with sp.Popen([str(d/'movie'),*map(str,range(480))],cwd=d/'3',env=dict(os.environ,MOVIE_PIPE='1'),stdout=sp.PIPE) as render, sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(480):
  i=j//2
  assert render.stdout.readline()==b'P6\n' and render.stdout.readline()==b'720 1280\n' and render.stdout.readline()==b'255\n'
  im=Image.frombytes('RGB',(720,1280),render.stdout.read(720*1280*3))
  if j in records: im.save(rawdir/f'{j:03d}.ppm')
  if j==175:im.save('cover.jpg',quality=96,subsampling=0)
  draw=ImageDraw.Draw(im)
  for a,b,text in subs:
   if a<=i<=b:
    y=1075 if i<69 or i>=118 else 1148
    draw.text((360,y),text,font=font,anchor='mm',fill='white',stroke_width=5,stroke_fill='#231919')
  proc.stdin.write(im.tobytes())
if render.returncode or proc.returncode:raise SystemExit(1)
