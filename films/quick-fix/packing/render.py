"""Portrait CPU port of the twenty plate / lens / words pipeline."""
from PIL import Image, ImageDraw, ImageFont, ImageFilter,ImageChops
from pathlib import Path
from functools import lru_cache
import numpy as np, json, subprocess,sys,math
W,H=720,1280
size=W,H
cut=json.load(open('cut.json'))
shots=cut['shots']
def font(n):
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',n,index=2)
@lru_cache(None)
def sheet(n):return Image.open(f'assets/{n}.png').convert('RGB')
@lru_cache(None)
def plate(k):
 if k==8:return sheet(3)
 x,y=470*(k%2),836*(k//2%2)
 return sheet(1+k//4).crop((x+4,y+7,x+466,y+829))
def display(val):
 im=plate(7).copy()
 mask=Image.new('L',(462*3,822*3))
 d=ImageDraw.Draw(mask)
 def seg(x,y,a,b):
  p=[(0,0),(3,-3),(a-3,-3),(a,0),(a-3,3),(3,3)] if a else [(0,0),(3,3),(3,b-3),(0,b),(-3,b-3),(-3,3)]
  d.polygon([((i+x)*3,(j+y)*3) for i,j in p],fill=255)
 for x,num in zip([145,187,244],val):
  if num==' ':continue
  for j in ['abcdef','bc','abged','abgcd','fgbc','afgcd','afgecd','abc','abcdefg','abcdfg'][int(num)]:
   seg(*dict(a=(x+1,151,27,0),b=(x+29,152,0,25),c=(x+29,179,0,25),d=(x+1,205,27,0),e=(x,179,0,25),f=(x,152,0,25),g=(x+1,178,27,0))[j])
 d.ellipse((674,594,697,617),fill=255)
 d.text((875,548),'kg',font=font(80),anchor='lm',fill=255)
 im.paste((27,39,33),(0,0,462,822),mask.resize(im.size,Image.Resampling.LANCZOS).filter(ImageFilter.GaussianBlur(.55)))
 return im
display=lru_cache(None)(display)
@lru_cache(None)
def title(s,style):
 im=Image.new('RGBA',(W,132));d=ImageDraw.Draw(im)
 f=font(47 if style==1 else 42)
 if style==2:
  d.rounded_rectangle((119,29,601,105),12,fill=(255,244,207,250))
  d.text((360,63),s,font=font(39),anchor='mm',fill='#26241f')
 else:
  d.text((360,68),s,font=f,anchor='mm',fill='#201709',stroke_width=6,stroke_fill='#201709')
  d.text((360,64),s,font=f,anchor='mm',fill=['#fffdf4','#ffda55'][style],stroke_width=4,stroke_fill='#201709')
 return im
Y,X=np.mgrid[:H,:W]
vignette=Image.fromarray(np.uint8(255*np.clip(1.025-.27*((X/W-.5)**2+(Y/H-.5)**2)-.13*np.clip((Y/H-.69)/.31,0,1),0,1)))
shade=Image.merge('RGB',[vignette]*3)
stamp=Image.new('RGBA',(370,50))
d=ImageDraw.Draw(stamp)
d.rounded_rectangle((0,4,7,39),3,fill='#ffd24d')
d.text((21,19),'先别费劲   /   01    ·    AI 情景短剧',font=font(25),anchor='lm',fill='#fffced',stroke_width=1,stroke_fill=(32,24,12,110))
def frame(i):
 j=max(j for j,s in enumerate(shots) if i>=s[0])
 a,k,A,B=shots[j]; b=shots[j+1][0] if j+1<len(shots) else cut['frames']
 u=(i-a)/(b-a); m=u*.68+u*u*(3-2*u)*.32
 if i<54:m=1-(1-u)**6
 if k==5:m=u*u*(3-2*u)
 if k==2:m=1-(1-u)**4
 z,x,y=[p+(q-p)*m for p,q in zip(A,B)]
 if k==9:
  f=i-174
  if f<115:f=84 if 84<=f<96 else f//2*2
  else:f=min(f,139)
  im=Image.open('frames/%03d.png'%f).convert('RGB')
 else:im=plate(k)
 if k==7:
  v=next(v for f,v in [(404,'208'),(401,'207'),(397,'209'),(394,'204'),(391,'196'),(388,'170'),(385,'142'),(382,' 89'),(379,' 47'),(372,' 00')] if i>=f+72)
  im=display(v)
 w,h=im.size;ww=w/z;hh=h/z
 l=(w-ww)*x;t=(h-hh)*y
 if k==4:
  l+=math.sin(i*2.6)*1.1;t+=math.sin(i*3.7)*1.6
 if k==7 and i<481:
  l+=math.sin(i*.61)*1.6;t+=math.sin(i*.46)*1.4
 l=max(0,min(l,w-ww));t=max(0,min(t,h-hh))
 im=im.resize(size,Image.Resampling.BICUBIC,box=(l,t,l+ww,t+hh))
 im=ImageChops.multiply(im,shade)
 if k!=8:im.paste(stamp,(41,67),stamp)
 if k==9:
  d=ImageDraw.Draw(im)
  d.text((360,1050),'三维剖面示意  ·  加速演示',font=font(28),anchor='mm',fill='#fff9ec',stroke_width=1,stroke_fill='#27635d')
 for beg,end,s,style in cut['lines']:
  if beg<=i<end:
   tag=title(s,style)
   im.paste(tag,(0,(854 if style==2 else 914)+max(0,3-(i-beg))**2),tag)
 return im
if __name__=='__main__':
 if 'review' in sys.argv:
  out=Image.new('RGB',(5*216,3*384))
  for j,i in enumerate([12,66,130,167,176,212,240,262,287,304,354,415,490,535,581]):
   out.paste(frame(i).resize((216,384)),(216*(j%5),384*(j//5)))
  out.save('check.jpg',quality=93)
 else:
  p=subprocess.Popen('ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -c:v libx264 -preset fast -crf 16 -threads 3 -pix_fmt yuv420p -g 24 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 part0.mp4'.split(),stdin=subprocess.PIPE)
  for i in range(cut['frames']):p.stdin.write(frame(i).tobytes())
  p.stdin.close();assert p.wait()==0
