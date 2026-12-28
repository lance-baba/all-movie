from PIL import Image, ImageFilter, ImageDraw, ImageFont, ImageEnhance
import json,numpy as np, math,sys,subprocess
from functools import lru_cache
from motion import *
size=(720,1280)
plate=Image.open('car.png').convert('RGB').resize(size,Image.Resampling.LANCZOS)
lines=json.load(open('lines.json'))
@lru_cache(None)
def font(n,serif=False):
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto%sCJK-Bold.ttc'%('Serif' if serif else 'Sans'),n,index=2)
@lru_cache(None)
def still(j):
 p=Image.open(['cast.png','hands.png'][j//4]).convert('RGB')
 w,h=p.width//2,p.height//2
 x,y=j%2*w,j//2%2*h
 return p.crop((x+4,y+4,x+w-4,y+h-4))
def crop(p,z=1,x=.5,y=.5):
 w=min(p.width,p.height*9/16)/z;h=w*16/9
 l=x*(p.width-w);t=y*(p.height-h)
 return p.resize(size,Image.Resampling.BICUBIC,(l,t,l+w,t+h))
@lru_cache(95)
def case(i,y):
 a=Image.open('layers/%d_%03d.png'%(i,y))
 m=a.getchannel('A').filter(ImageFilter.GaussianBlur(.68))
 c=a.convert('RGB').resize((480,521),Image.Resampling.BOX).filter(ImageFilter.GaussianBlur(.72)).resize(a.size)
 # skylight falls off behind the sill
 k=min(1,max(0,(y-10)/60))
 rgb=np.asarray(c).astype('float32')
 yy,xx=np.ogrid[0:a.height,0:720]
 light=(1-.24*k-.10*xx/720-.1*yy/a.height)
 rgb=rgb*light[:,:,None]*np.array([(1.0 if i==2 else .97),(.925 if i==2 else 1.02),(.64 if i==2 else 1.055)])+5
 c=Image.fromarray(np.clip(rgb,0,255).astype('uint8'))
 return c,m
def ground(x,y):
 dist=(y+142+92.6*.36)/1.062826
 return 360+x*1102.4/dist,244+92.6*1.062826*1102.4/dist
@lru_cache(96)
def trunk(seq):
 p=plate.copy()
 for i,y in seq:
  c,m=case(i,y)
  shadow=Image.new('L',size)
  d=ImageDraw.Draw(shadow)
  d.polygon([ground(x,y+dy) for x,dy in ((-39,-14),(42,-14),(43,17),(-36,17))],198)
  shadow=shadow.resize((180,320)).filter(ImageFilter.GaussianBlur((9+max(0,14-y)*.48)*.25)).resize(size)
  p.paste((9,7,7),(0,0,720,1280),shadow)
  occl=m.resize((180,195)).filter(ImageFilter.GaussianBlur(7)).resize(m.size)
  p.paste((8,6,6),(12,354,732,1135),occl.point(lambda x:x*.55))
  p.paste(c,(0,359),m)
 return p
def load(base,k,t,start,reverse=False):
 n=moves[k][2]
 frame=round(t*24)-round(start*24)
 if reverse:frame=n-frame
 if frame<0:return trunk(tuple(base))
 return trunk(tuple(base+[path(k)[min(frame,n)]]))
r,b,y,Y=[path(k)[-1] for k in 'rbyY']
def image(t):
 if t<0:
  p=crop(still(0),1.16+.03*t,.52,.83)
  p=ImageEnhance.Brightness(p).enhance(.59)
  d=ImageDraw.Draw(p)
  d.text((360,641),'第 一 站',font=font(132,True),anchor='mm',fill='#fff1d1',stroke_width=2,stroke_fill='#482811')
 elif t<2.4:p=crop(still(0),1+.027*t,.58,.58)
 elif t<3.46:p=load([],'r',t,2.42)
 elif t<3.71:p=crop(still(5),1.21,.42,.38)
 elif t<4.58:p=load([r],'b',t,3.71)
 elif t<4.88:p=crop(still(4),1.21,.6,.33)
 elif t<6.16:p=load([r,b],'y',t,4.88)
 elif t<8.2:p=crop(still(1),1.07-(t-6.16)*.03,.6,.45)
 elif t<9.8:p=crop(trunk((r,b,y)),1.02+(t-8.2)*.18,.5,.46)
 elif t<11.8:p=crop(still(2),1+.038*(t-9.8),.46,.65)
 elif t<12.46:p=crop(still(4),1+(t-11.8)*.09,.62,.38)
 elif t<12.96:p=load([r,b],'y',t,12.46,True)
 elif t<13.8:p=crop(still(5),1+(t-12.96)*.08,.41,.45)
 elif t<14.5:p=load([r],'b',t,13.8,True)
 elif t<15.58:p=load([],'r',t,14.66,True)
 elif t<18.63:p=crop(still(3),1.1-.033*(t-15.65),.5,.55)
 elif t<21.8:p=crop(still(6),1.315-.028*(t-18.63),.003,.146)
 elif t<23.12:p=load([],'Y',t,21.83)
 elif t<24.5:p=crop(load([Y],'b',t,23.12),1.14,.5,.51)
 else:p=crop(still(7),1.095-.037*(t-24.5),.5,.4)
 for a,e,s,txt in lines:
  if a<=t<e:
   p=p.copy()
   d=ImageDraw.Draw(p)
   d.text((360,1020),txt,font=font(min(48,int(636/len(txt)))),anchor='mm',fill='#fff6e1',stroke_width=4,stroke_fill='#22190e')
 return p
if __name__=='__main__':
 if 'test' in sys.argv:
  out=Image.new('RGB',(900,960))
  for j,t in enumerate([-1,1,3.5,4.65,5.8,7,9.5,10.9,12,13.42,15.88,19,20.7,24,25]):
   try:p=image(t)
   except FileNotFoundError:continue
   out.paste(p.resize((180,320)),(180*(j%5),320*(j//5)))
  out.save('/tmp/test.jpg',quality=93)
 else:
  cmd='ffmpeg -v error -y -f rawvideo -pixel_format rgb24 -video_size 720x1280 -framerate 24 -i - -i mix.wav -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -preset veryfast -crf 16 -threads 3 -pix_fmt yuv420p -c:a aac -b:a 192k -movflags +faststart first-stop.mp4'
  proc=subprocess.Popen(cmd.split(),stdin=subprocess.PIPE)
  for j in range(684):proc.stdin.write(image((j-36)/24).tobytes())
  proc.stdin.close();assert proc.wait()==0
