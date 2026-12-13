"""24 fps. Locked one-to-one to animation time in film.cpp."""
from PIL import Image,ImageDraw,ImageFont
from functools import lru_cache
from pathlib import Path
import math,subprocess,time,sys
@lru_cache(None)
def font(n):
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',n,index=2)
lines=[(.20,2.31,'要我搭把手吗？',0,1077),(2.53,3.66,'就两颗。',1,959),(3.70,4.99,'你歇着！',1,1040),(11.28,12.96,'收工！',1,971),(20.06,22.22,'哥，醒醒。',1,996)]
def img(i):
 path=Path('raw/%03d.ppm'%i)
 for _ in range(600):
  if path.exists() and path.stat().st_size==4320016:break
  time.sleep(.5)
 im=Image.open(path).resize((720,1280),Image.Resampling.LANCZOS)
 return im
def top(d):
 d.rounded_rectangle((40,64,48,103),4,fill='#ffcc42')
 d.text((64,81),'先别费劲   /   02    ·    动画短剧',font=font(25),anchor='lm',fill='#fffdf3',stroke_width=1,stroke_fill='#1a3636')
def frame(i):
 im=img(i);d=ImageDraw.Draw(im)
 t=i/24
 top(d)
 for a,b,line,c,y in lines:
  if a<=t<b:
   s=53+round(4*math.sin(math.pi*max(0,min(1,(t-a)/.23))))
   d.text((360,y+5),line,font=font(s),fill='#201912',stroke_width=6,stroke_fill='#201912',anchor='mm')
   d.text((360,y),line,font=font(s),fill=['#fffceb','#ffdb51'][c],stroke_width=4,stroke_fill='#201912',anchor='mm')
 if 17.01<t<19.71:
  for j in range(3):
   p=(.26*j+(t-17.01)*.66)%1
   x=451+85*math.sin(p*2.92)+99*min(1,(t-17)/2)
   y=351-215*p
   d.text((round(x),round(y)),'Z',font=font(25+round(39*p)),fill='#e5ffff',stroke_width=3,stroke_fill='#113e3e',anchor='mm')
 if 19.71<=t<=21.0:
  for a in [19.975,20.834]:
   u=(t-a)/.16
   if 0<=u<=1:
    for th in [-.55,-.96,-1.39]:
     pt=lambda r:(round(397+r*math.cos(th)),round(552+r*math.sin(th)))
     d.line([pt(20+39*u),pt(75+17*u)],fill='#ffda58',width=9)
 return im
def cover():
 im=img(20)
 d=ImageDraw.Draw(im)
 d.rounded_rectangle((45,60,314,126),10,fill='#ffcf37')
 d.text((180,90),'先别费劲   /   02',font=font(33),anchor='mm',fill='#13272a')
 for y,txt,sz,c in [(182,'就拧两颗',97,'#fffbe7'),(1085,'螺丝？',119,'#ffdb51')]:
  d.text((360,y+6),txt,font=font(sz),anchor='mm',fill='#14282a',stroke_width=9,stroke_fill='#14282a')
  d.text((360,y),txt,font=font(sz),anchor='mm',fill=c,stroke_width=5,stroke_fill='#14282a')
 im.save('cover.jpg',quality=95)
if __name__=='__main__':
 cover()
 if 'poster' in sys.argv:quit()
 cmd='ffmpeg -nostdin -v error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -i music.wav -c:v libx264 -threads 3 -preset fast -crf 16 -pix_fmt yuv420p -g 24 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 -c:a aac -b:a 192k -af volume=0.65dB -movflags +faststart'.split()
 p=subprocess.Popen(cmd+['-metadata','title=先别费劲 02｜就拧两颗螺丝','-metadata','comment=原创三维动画喜剧。剧情演绎，非性能测试。','two.mp4'],stdin=subprocess.PIPE)
 for i in range(552):
  p.stdin.write(frame(i).tobytes())
  if i%72==71:print(i+1,flush=True)
 p.stdin.close();assert p.wait()==0
