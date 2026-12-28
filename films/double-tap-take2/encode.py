from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['B'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',18,index=2)
subs=[(0,15,'哎，我手机呢？'),(16,30,'谁先找到，'),(31,49,'谁就不用洗碗。'),(50,61,'我开了静音，'),(62,77,'打电话可没用啊。'),(116,131,'静音也能响？'),(132,155,'双击钥匙扣，就能找手机。'),(156,177,'那洗碗，有快捷键吗？'),(178,188,'有啊！')]
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','270x480','-framerate','12','-i','-','-i',str(d/'mix.wav'),'-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-ac','2','-c:a','aac','-b:a','128k','-c:v','libx264','-preset','veryfast','-crf','17','-g','24','-movflags','+faststart','film.mp4']
with sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(240):
  i=j
  im=Image.open(d/f'3/frames/{j:03d}.ppm')
  assert im.size==(270,480)
  draw=ImageDraw.Draw(im)
  if j==143:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:
    y=39 if 142<=i<=155 else 409 if (50<=i<=67 or 156<=i<=177) else 398
    draw.text((135,y),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
