from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
import os,subprocess as sp
d=Path(os.environ['D'])
font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',64,index=2)
small=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',52,index=2)
subs=[(0,11,'我钥匙呢？'),(12,25,'刚还在这儿啊。'),(30,41,'别翻了'),(42,58,'我让它响一下。'),(91,108,'会不会在兜里？'),(109,129,'不可能，兜里没有。'),(161,179,'这东西没白买。')]
# Burn in the approved subtitle cues at master resolution. Keep the raw plates untouched.
cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1080x1920','-framerate','24','-i','-','-i',str(d/'mix.wav'),'-vf','hqdn3d=3:2.5:3:2,scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-af','loudnorm=I=-16:TP=-1.8:LRA=8','-ar','48000','-c:a','aac','-b:a','192k','-c:v','libx264','-preset','veryfast','-crf','16','-g','48','-movflags','+faststart','film.mp4']
with sp.Popen(cmd,stdin=sp.PIPE) as proc:
 for j in range(360):
  i=j//2
  im=Image.open(d/f'frames/{j:03d}.ppm')
  assert im.size==(1080,1920)
  draw=ImageDraw.Draw(im)
  if j==78:im.save('cover.jpg',quality=94)
  for a,b,text in subs:
   if a<=i<=b:draw.text((540,1564),text,font=font,anchor='mm',fill='white',stroke_width=7,stroke_fill='#20191a')
  if 30<=i<63:
   draw.text((540,1376),'钥匙防丢器  ·  '+('响铃中' if i>=51 else '播放声音'),font=small,anchor='mm',fill='#ffeaad',stroke_width=6,stroke_fill='#18191d')
  proc.stdin.write(im.tobytes())
if proc.returncode:raise SystemExit(proc.returncode)
sp.run(['ffmpeg','-v','error','-y','-i','film.mp4','-vf','scale=540:960:flags=lanczos','-c:v','libx264','-preset','fast','-crf','20','-g','48','-c:a','copy','-movflags','+faststart','phone.mp4'],check=True)
