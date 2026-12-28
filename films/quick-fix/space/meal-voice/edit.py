from fit import *
from opening import opening
import subprocess,sys
lines=json.load(open('lines.json'))
size=(720,1280)
@lru_cache(None)
def pic(n):
 p=Image.open('meal.png' if n<4 else 'extra.png').convert('RGB')
 w,h=p.width//2,p.height//2
 x=n%2*w;y=(n//2%2)*h
 return p.crop((x+4,y+5,x+w-4,y+h-5))
@lru_cache(None)
def backdrop(n):return ImageOps.fit(pic(n),size).filter(ImageFilter.GaussianBlur(26))
@lru_cache(None)
def tub():
 im=Image.new('RGBA',(306,179))
 d=ImageDraw.Draw(im)
 rect(d,(12,13,293,178),24,'#d8e9e8','#658887',4)
 rect(d,(21,35,284,165),17,'#fff3d8')
 rng=np.random.default_rng(22)
 for j in range(59):
  x=rng.integers(151,250);y=rng.integers(36,129)
  rect(d,(x,y,x+33,y+35),9,['#f3af39','#be611b','#d78822'][j%3],'#bd6326')
 for i in range(240):
  x=rng.integers(29,140);y=rng.integers(43,153)
  d.ellipse((x,y,x+9,y+6),'#fff9eb','#edddc7')
 rect(d,(0,1,305,34),10,'#9eb998','#5f816f',3)
 rect(d,(92,9,214,54),9,'#b6cfa8','#5f816f',3)
 return im
def side(t):
 im=Image.new('RGB',size,'#9dbdb9');d=ImageDraw.Draw(im)
 rect(d,(22,262,414,898),18,'#d8ece8','#809f9c',4)
 rect(d,(20,807,416,849),9,'#618884','#effff9',3)
 rect(d,(20,454,416,500),9,'#618884','#effff9',3)
 for x in [49,170,290]:
  rect(d,(x,304,x+100,453),20,'#eda852','#fcf8e4',4)
  rect(d,(x-2,295,x+102,329),11,'#fcf8e4')
  rect(d,(x+4,359,x+98,411),2,'#fbf0d7')
 b=tub();im.paste(b,(62,628),b)
 x=round(763-347*ease((t-.1)/1.21)+129*ease((t-1.99)/.68))
 im.paste(b,(x,449),b)
 if t>=1.31:
  d.line((416,451,416,499),'#f5431c',10)
  d.line((417,451,581,451),'#f5431c',4)
  d.text((503,408),'盖子卡住了',font=font(29),anchor='mm',fill='#782609')
 return im
shots=[(0,0,1.55,1.31,.78),(1.02,4,1.01,1.1,.3),(2.61,0,1,1.05,.13),(5,1,1,1.04,.5),(7,2,1.02,1.35,.42),(9,-1,1,1,0),(12.2,-2,1,1,0),(15.36,5,1,1.15,.21),(17.16,1,1.08,1,.5),(19.6,6,1,1.08,.43),(21.25,7,1.06,1,.53),(23.71,4,1.18,1.03,.27),(25.87,3,1,1.044,.5),(28.39,7,1.26,1.31,.15),(29.57,3,1.04,1,.5)]
def frame(i):
 if i<36:return opening(cfg['meal'],pic,size,i/36)
 t=(i-36)/24
 j=max(j for j,s in enumerate(shots) if s[0]<=t)
 a,n,f,g,y=shots[j];b=shots[j+1][0] if j+1<len(shots) else 32
 u=(t-a)/(b-a)
 if n==-1:im=render('meal',u*5.96)
 elif n==-2:im=side(t-a)
 else:
  p=pic(n);z=f+(g-f)*u*(2-u)
  if n in [1,3]:
   im=backdrop(n).copy();w=round(720*z);h=round(w*p.height/p.width)
   im.paste(p.resize((w,h)),((720-w)//2,(1280-h)//2))
  else:
   w=min(p.width,p.height*9/16)/z;h=w*16/9
   l=(p.width-w)*.5;r=(p.height-h)*y
   im=p.resize(size,Image.Resampling.BICUBIC,box=(l,r,l+w,r+h))
 d=ImageDraw.Draw(im)
 if n<0:d.text((360,1118),'俯视示意' if n==-1 else '侧视示意',font=font(28),anchor='mm',fill='white',stroke_width=2,stroke_fill='#32403b')
 for start,end,who,s in lines:
  if start<=t<end:
   q=font(min(53,int(632/len(s))))
   d.text((360,988),s,font=q,anchor='mm',fill='#ffda51' if who==95 else 'white',stroke_width=5,stroke_fill='#22170e')
 return im
if __name__=='__main__':
 if 'preview' in sys.argv:
  a=Image.new('RGB',(900,1280))
  for j,t in enumerate([0,2,5.6,9,10.1,11,13,14,15.5,16.8,17.35,17.85,18.8,19.5,21,23,25,26.7,28.7,30]):a.paste(frame(round(t*24)).resize((180,320)),(j%5*180,j//5*320))
  a.save('preview.jpg',quality=93)
 else:
  p=subprocess.Popen('ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -c:v libx264 -threads 3 -preset veryfast -crf 16 -pix_fmt yuv420p -g 24 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 silent.mp4'.split(),stdin=subprocess.PIPE)
  for i in range(804):p.stdin.write(frame(i).tobytes())
  p.stdin.close();assert p.wait()==0
