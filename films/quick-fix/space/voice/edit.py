from fit import *
from opening import opening
import subprocess,sys
lines=json.load(open('lines.json'))
@lru_cache(None)
def pic(n):
 p=Image.open('socket.png' if n<4 else 'trip.png').convert('RGB')
 w,h=p.width//2,p.height//2
 x=n%2*w;y=n//2%2*h
 return p.crop((x+4,y+5,x+w-4,y+h-5))
@lru_cache(None)
def desk():
 Y,X=np.mgrid[:1280,:720];f=1+.041*np.sin(Y*.29+2*np.sin(X*.01+Y*.04))+.12*np.sin(X*.012+Y*.026)+np.random.default_rng(31).normal(0,.035,X.shape)
 im=Image.fromarray(np.clip(f[:,:,None]*[151,86,45],0,255).astype('uint8'))
 d=block(im,(62,283,314,736),42,'#f16e35','#b14420',15)
 for x in range(152,240,24):d.ellipse((x-5,658,x+5,668),fill='#fffcef')
 d=block(im,(393,215,659,736),44,'#11181d','#303332',8)
 rect(d,(406,231,646,716),35,'#17232c','#425360',2)
 rect(d,(487,239,565,258),10,'black')
 return im
def swap(t):
 im=desk().copy();d=ImageDraw.Draw(im)
 x=188+round(338*ease((t-.71)/.89))
 y=735+round(85*(ease((t-.27)/.44)-ease((t-1.61)/.44)))
 pts=[(round(x+(362-x)*ease(j/100)),y+48+j*6) for j in range(101)]
 d.line(pts,'#cdbfb5',26);d.line(pts,'#fff9f2',20)
 rect(d,(x-16,y-16,x+16,y+4),3,'#afaaaa')
 rect(d,(x-31,y,x+31,y+61),10,'#fffaf6','#d8c9bc',2)
 if y==735:rect(d,(x-21,y-16,x+21,y-1),0,'#f16e35' if x==188 else '#303332')
 rect(d,(458,432,590,496),9,None,'white',4)
 rect(d,(591,450,596,477),2,'white')
 ok=t>=2.05
 rect(d,(466,440,498 if ok else 476,488),3,'#26df82' if ok else '#ef4c44')
 if ok:d.polygon([(533,426),(503,470),(526,470),(515,503),(551,458),(528,458)],fill='#ffffff')
 return im
shots=[(0,0,1,1.12,.5,.28),(3.75,1,1.58,1.73,.5,.09),(6,-1,0,0,0,0),(10.6,1,1.78,1.96,.5,.145),(12.28,2,1.06,1.36,.36,.76),(13.65,2,1.81,1.91,.36,.75),(15.2,-2,0,0,0,0),(17.56,4,1.14,1,.5,.65),(19,5,1.02,1.18,.55,.49),(21.24,6,1,1.18,.4,.23),(24.7,6,1.52,1.61,.4,.194),(26.65,7,1.03,1,.5,.38)]
def frame(i):
 if i<36:return opening(cfg['socket'],pic,(720,1280),i/36)
 t=(i-36)/24
 j=max(j for j,s in enumerate(shots) if s[0]<=t)
 a,n,f,g,x,y=shots[j];b=shots[j+1][0] if j+1<len(shots) else 29
 u=(t-a)/(b-a)
 if n==-1:im=render('socket',6*u)
 elif n==-2:im=swap(t-a)
 else:
  p=pic(n);w=min(p.width,p.height*9/16)/(f+(g-f)*u*(2-u));h=w*16/9
  l=(p.width-w)*x;r=(p.height-h)*y
  im=p.resize((720,1280),Image.Resampling.BICUBIC,box=(l,r,l+w,r+h))
 d=ImageDraw.Draw(im)
 if n==4 and t>17.82:d.text((360,993),'一小时后',font=font(42),anchor='mm',fill='white',stroke_width=4,stroke_fill='#231813')
 if n<0:d.text((360,1110),'动作示意',font=font(28),anchor='mm',fill='white',stroke_width=2,stroke_fill='#241911')
 for start,end,who,s in lines:
  if start<=t<end:
   q=font(min(53,int(635/len(s))))
   d.text((360,990),s,font=q,anchor='mm',fill='#ffda51' if who==95 else 'white',stroke_width=5,stroke_fill='#22170e')
 return im
if __name__=='__main__':
 if 'preview' in sys.argv:
  a=Image.new('RGB',(900,1280))
  for j,t in enumerate([0,2,5.6,9,10.1,11,13,14,15.5,16.8,17.35,17.85,18.8,19.5,21,23,25,26.7,28.7,30]):a.paste(frame(round(t*24)).resize((180,320)),(j%5*180,j//5*320))
  a.save('preview.jpg',quality=93)
 else:
  p=subprocess.Popen('ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -c:v libx264 -threads 3 -preset veryfast -crf 16 -pix_fmt yuv420p -g 24 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 silent.mp4'.split(),stdin=subprocess.PIPE)
  for i in range(732):p.stdin.write(frame(i).tobytes())
  p.stdin.close();assert p.wait()==0
