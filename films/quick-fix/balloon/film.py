from PIL import Image, ImageFont,ImageDraw,ImageEnhance,ImageFilter
import numpy as np,math,json,subprocess,sys
from functools import lru_cache
S=720,1280
def ease(u):
 u=min(1,max(0,u));return u*u*(3-2*u)
lines=json.load(open('lines.json'))
@lru_cache(None)
def font(n,s='Sans'):return ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto'+s+'CJK-Bold.ttc',n,index=2)
@lru_cache(None)
def still(i):
 if i>=8:return Image.open(['hand.png','electric.png'][i-8]).convert('RGB').resize(S)
 im=Image.open(['cast.png','hall.png'][i//4]).convert('RGB')
 w,h=im.width//2,im.height//2
 x=(i%2)*w;y=(i//2%2)*h
 return im.crop((x+4,y+4,x+w-4,y+h-4))
def shot(i,z=1,x=.5,y=.5):
 im=still(i);w=min(im.width,im.height*9/16)/z;h=w*16/9
 a=(im.width-w)*x;b=(im.height-h)*y
 return im.resize(S,Image.Resampling.BICUBIC,(a,b,a+w,b+h))
# Axisymmetric latex membrane. Recompute projected silhouette and window highlights as volume grows.
@lru_cache(100)
def orb(step):
 u=step/100
 yy,xx=np.ogrid[-1:1:420j,-1.06:1.06:420j]
 X=xx/(1-(.24-.13*u)*yy)
 r=X**2+yy**2
 Z=np.sqrt(np.clip(1-r,0,1))
 light=np.maximum(0,-.73*X-.52*yy+.44*Z)
 gloss=np.exp(-((X+.68)**2*18+(yy+.42)**2*14))
 rim=(1-Z)**2
 win=np.zeros_like(Z)
 for a in [-.61,-.535,-.457,.55,.62]:
  for b in [-.33,-.235]:
   win+=np.exp(-((X-a)/.027)**6-((yy-b-.11*X**2)/.043)**6)
 glow=gloss*.68+rim*.38+win*.36+np.exp(-((X+.72)**2+(yy+.46)**2)*130)*.45
 v=(.62+.32*u+.21*light-.08*yy+.07*Z)
 rgb=v[:,:,None]*[222,61,46]+glow[:,:,None]*[121,171,156]+u*np.array([2,19,18])
 rgb+=np.random.default_rng(44).normal(size=Z.shape)[:,:,None]*1.6
 return Image.fromarray(np.clip(np.dstack([rgb,255*np.clip((1-r)*95,0,1)]),0,255).astype('uint8')).filter(ImageFilter.GaussianBlur(.65))
def inflate(t,manual):
 p=still(8 if manual else 9).copy()
 if manual:
  q=(t-.14)/.426
  phase=q%1
  push=ease(phase/.48)-ease((phase-.49)/.49) if 0<=q<6 else 0
  v=min(6,max(0,math.floor(q)+ease(phase/.48)))/6
  # Rigid translation of plunger and gripping hand. Barrel stays fixed.
  a=round(67*push)
  p.paste(still(8).crop((256,999+a,720,1280)),(256,999))
  p=p.crop((0,0,720,1200)).resize(S)
  x,y=360,714
 else:
  v=ease((t-.39)/2.94);x,y=356,821
 if v<=0:return p
 u=v**.55
 h=round(103+u*(510 if manual else 602))
 w=round(h*(.52+.45*u))
 x+=round(math.sin(t*8)*u*5)
 b=orb(round(u*100)).resize((w,h))
 d=ImageDraw.Draw(p)
 d.rounded_rectangle((x-9,y-25,x+9,y+1),7,fill='#bf3829')
 p.paste(b,(x-w//2,y-h-9),b)
 return p
def render(t):
 if t<0:
  p=ImageEnhance.Brightness(shot(0,1.09,.5,.4)).enhance(.56)
  ImageDraw.Draw(p).text((360,641),'就吹一个',font=font(133,'Serif'),anchor='mm',fill='#ffebcb',stroke_width=2,stroke_fill='#553224')
 elif t<1.04:p=shot(1,2.09+.06*t,.61,.035)
 elif t<1.8:p=shot(9,1.34-.08*(t-1.04),.51,.99)
 elif t<4.5:p=shot(0,1.09-.03*(t-1.8),.44,.33)
 elif t<7.5:p=inflate(t-4.5,True)
 elif t<9.5:p=shot(2,1.01+.035*(t-7.5),.66,.06)
 elif t<11.45:p=shot(6,1+.035*(t-9.5),.47,.35)
 elif t<12.75:p=shot(4,1.22-.16*(t-11.45))
 elif t<14.66:p=shot(5,1.18-.09*(t-12.75))
 elif t<17:p=shot(3,1.16-.065*(t-14.66),.68,.25)
 elif t<21.2:p=inflate(t-17,False)
 elif t<22.98:p=shot(6,1.23-.05*(t-21.2),.55,.21)
 else:p=shot(7,1.18-.056*(t-22.98),.5,.42)
 d=ImageDraw.Draw(p)
 for a,b,s,line in lines:
  if a<=t<b:d.text((360,1004),line,font=font(min(49,635//len(line))),fill='#fff2d9',stroke_width=4,stroke_fill='#291709',anchor='mm')
 return p
if __name__=='__main__':
 if 'check' in sys.argv:
  out=Image.new('RGB',(640,1136))
  for j,t in enumerate([-1,1.25,3,4.55,5.23,7.18,8.2,10.1,12,13.56,15.7,17.12,18.49,20.7,22.2,24.4]):
   out.paste(render(t).resize((160,284)),((j%4)*160,j//4*284))
  out.save('board.jpg',quality=95)
  render(-.4).save('cover.jpg')
 else:
  proc=subprocess.Popen('ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -i mix.wav -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -pix_fmt yuv420p -c:v libx264 -crf 17 -preset veryfast -threads 3 -c:a aac -b:a 160k -movflags +faststart balloon.mp4'.split(),stdin=subprocess.PIPE)
  for i in range(660):proc.stdin.write(render(i/24-1.5).tobytes())
  proc.stdin.close();assert proc.wait()==0
