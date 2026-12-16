from PIL import Image,ImageFont,ImageDraw,ImageFilter
import numpy as np,sys,math
def ease(a,b,x):
 t=max(0,min(1,(x-a)/(b-a)))
 return t*t*(3-2*t)
def card(title,age):
 im=Image.new('RGBA',(400,808))
 d=ImageDraw.Draw(im)
 f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc',112,index=2)
 small=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Regular.ttc',49,index=2)
 for i,g in enumerate(title):d.text((216,269+i*153),g,(255,244,205),font=f,anchor='mm')
 d.line([(215,98),(215,185)],(255,226,148),3)
 d.polygon([(215,188),(207,173),(215,147),(223,173)],(255,226,148))
 d.line([(215,553),(215,700)],(255,226,148),3)
 bottom=361+len(age)*59
 d.rounded_rectangle((73,332,145,bottom),6,(157,37,18,242),outline=(244,177,112),width=3)
 for i,g in enumerate(age):d.text((109,373+i*59),g,(255,244,208),font=small,anchor='mm')
 sh=Image.new('RGBA',im.size,(24,13,10,255))
 sh.putalpha(im.getchannel('A').filter(ImageFilter.MaxFilter(11)).filter(ImageFilter.GaussianBlur(14)))
 return Image.alpha_composite(sh,im).resize((132,266),Image.Resampling.LANCZOS)
chapters=[(.29,'凡骨','十六岁'),(24.79,'筑基','十七岁'),(41.54,'金丹','十九岁'),(60.27,'渡劫','廿二岁'),(76.69,'剑尊','廿三岁')]
cards=[(x,card(y,z)) for x,y,z in chapters]
sin=sys.stdin.buffer;sout=sys.stdout.buffer
for i in range(102*24):
 t=i/24
 data=sin.read(1280*640*3)
 if len(data)!=1280*640*3:raise ValueError(i)
 im=Image.frombytes('RGB',(1280,640),data)
 for start,c in cards:
  u=t-start
  if 0<=u<3.09:
   alpha=ease(0,.46,u)*ease(3.09,2.39,u)
   a=c.getchannel('A').point(lambda x:x*alpha)
   im.paste(c,(36,151+round(21*math.exp(-2*u))),a)
 for cut,dur,hue in [(24,.59,(240,231,208)),(40,.68,(215,234,244)),(60,.46,(27,31,48)),(74,.45,(255,239,200)),(102,.97,(5,6,9))]:
  if abs(t-cut)<dur:
   w=ease(dur,0,abs(t-cut))
   im=Image.blend(im,Image.new('RGB',im.size,hue),w)
 sout.write(im.tobytes())
