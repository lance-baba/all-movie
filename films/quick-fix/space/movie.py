import os,json,subprocess,sys
from functools import lru_cache
from PIL import Image,ImageDraw,ImageFilter,ImageOps
from fit import cfg,render,font
from opening import opening,timing
stories=json.load(open('story.json'))
size=(720,1280)
@lru_cache(None)
def plate(k,n):
 p=Image.open(k+'.png').convert('RGB');w=p.width//2;h=p.height//2
 x=n%2*w;y=n//2*h
 return p.crop((x+4,y+5,x+w-4,y+h-5))
@lru_cache(None)
def bgblur(k,n):return ImageOps.fit(plate(k,n),size).filter(ImageFilter.GaussianBlur(25))
def frame(k,i):
 c=cfg[k];lead,off=timing(c)
 if i<lead:return opening(c,lambda n:plate(k,n),size,i/lead)
 t=(i-lead)/24
 shots=stories[k]
 j=max(j for j,s in enumerate(shots) if s[0]<=t)
 a,n,s,z,y,line,who=shots[j];b=shots[j+1][0] if j+1<len(shots) else 23
 u=(t-a)/(b-a)
 if n==-1:return render(k,t-a)
 f=s+(z-s)*u*(2-u)
 p=plate(k,n)
 if k=='meal' and (n in [1,3]):
  im=bgblur(k,n).copy()
  w=round(720*f);h=round(w*p.height/p.width*1.10)
  im.paste(p.resize((w,h)),((720-w)//2,(1280-h)//2))
 else:
  w=min(p.width,p.height*9/16)/f;h=w*16/9
  x=.92 if k=='socket' and j==2 else (.36 if k=='socket' and j==6 else .5)
  l=(p.width-w)*x;r=(p.height-h)*y
  im=p.resize(size,Image.Resampling.BICUBIC,box=(l,r,l+w,r+h))
 if line and a+.09<=t<b-.08:
  d=ImageDraw.Draw(im);q=font(min(54,int(634/len(line))))
  for dy,stroke,color in [(4,6,'#241911'),(0,4,['#fff9ef','#ffdd64'][who])]:
   d.text((360,1020+dy),line,font=q,anchor='mm',fill=color,stroke_width=stroke,stroke_fill='#241911')
 return im
def make(k):
 frame(k,0).save(k+'.jpg',quality=96)
 if 'preview' in sys.argv:
  out=Image.new('RGB',(900,960))
  for j,t in enumerate([0,2,5,8,9.6,11.5,12.9,13.43,15.4,16,19,20.4,21,22,24]):
   out.paste(frame(k,int(24*t)).resize((180,320)),(j%5*180,j//5*320))
  out.save(k+'-check.jpg',quality=95);return
 p=subprocess.Popen(('ffmpeg -nostdin -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i - -i '+k+'.wav -c:v libx264 -threads 2 -preset veryfast -crf 16 -g 24 -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 -c:a aac -b:a 192k -movflags +faststart').split()+['-metadata','title='+cfg[k]['title'],'-metadata','comment=AI 情景短剧，俯视动作为尺寸示意。',k+'.mp4'],stdin=subprocess.PIPE)
 for i in range(588):p.stdin.write(frame(k,i).tobytes())
 p.stdin.close();assert p.wait()==0
if __name__=='__main__':make(sys.argv[1])
