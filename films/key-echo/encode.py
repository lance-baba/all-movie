from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['D'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',16,index=2)
small=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',13,index=2)
subs=[(0,11,'我钥匙呢？'),(12,25,'刚还在这儿啊。'),(30,41,'别翻了'),(42,58,'我让它响一下。'),(91,108,'会不会在兜里？'),(109,129,'不可能，兜里没有。'),(161,179,'这东西没白买。')]
for i in range(180):
 im=Image.open(d/f'frames/{i:03d}.ppm')
 assert im.size==(270,480)
 draw=ImageDraw.Draw(im)
 for a,b,text in subs:
  if a<=i<=b:draw.text((135,391),text,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#20191a')
 if 30<=i<63:
  draw.text((135,344),'钥匙防丢器  ·  '+('响铃中' if i>=51 else '播放声音'),font=small,anchor='mm',fill='#ffeaad',stroke_width=2,stroke_fill='#18191d')
 if i==39:im.save('cover.jpg',quality=93)
 im.save(d/f'frames/{i:03d}.png')
sp.run(['ffmpeg','-v','error','-y','-framerate','12','-i',str(d/'frames/%03d.png'),'-i',str(d/'mix.wav'),'-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-c:a','aac','-b:a','144k','-c:v','libx264','-pix_fmt','yuv420p','-crf','18','-movflags','+faststart','-t','15','film.mp4'],check=True)
