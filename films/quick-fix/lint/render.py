import json,subprocess,sys
from opening import timing,opening
from PIL import Image,ImageDraw,ImageFont
from functools import lru_cache
from math import sin,pi
cfg=json.load(open('episode.json'))
fps=cfg['fps'];end=cfg['seconds'];shots=cfg['shots']
size=(720,1280)
lead,offset=timing(cfg)
total=end+offset
@lru_cache(None)
def font(n,bold=True):
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-'+('Bold' if bold else 'Regular')+'.ttc',n,index=2)
@lru_cache(None)
def plate(k):
 im=Image.open('assets/'+chr(97+k//4)+'.png').convert('RGB')
 w,h=im.width//2,im.height//2;x=k%2*w;y=(k//2%2)*h
 return im.crop((x+3,y+4,x+w-3,y+h-4))
def frame(t):
 j=max(j for j,s in enumerate(shots) if s[0]<=t)
 a,k,z0,z1,x,y,name=shots[j]
 b=shots[j+1][0] if j+1<len(shots) else end
 u=(t-a)/(b-a)
 if k=='roller':
  import roller
  im=roller.render(u)
 else:
  p=plate(k);z=z0+(z1-z0)*(1-(1-u)**(4 if j==0 else 1.55))
  h=p.height/z;w=h*9/16
  l=(p.width-w)*x;r=(p.height-h)*y
  im=p.resize(size,Image.Resampling.BICUBIC,box=(l,r,l+w,r+h))
 d=ImageDraw.Draw(im)
 if k=='roller':d.text((360,1105),'滚动粘毛  ·  动作示意',font=font(28),fill='#fff9ed',stroke_width=2,stroke_fill='#35221b',anchor='mm')
 for start,stop,s,v in cfg['lines']:
  if start<=t<stop:
   d.text((360,984),s,font=font(54),anchor='mm',fill='#251a12',stroke_width=6,stroke_fill='#251a12')
   d.text((360,980),s,font=font(54),anchor='mm',fill=['#fff9f0','#ffdb53'][v],stroke_width=4,stroke_fill='#251a12')
 return im
def movie_frame(i):
 if i<lead:return opening(cfg,plate,size,i/lead)
 return frame((i-lead)/fps)
def check():
 assert shots[0][0]==0 and all(a[0]<b[0] for a,b in zip(shots,shots[1:])) and shots[-1][0]<end
 for a,b,s,v in cfg['lines']:assert 0<=a<b<=end and font(54).getlength(s)<650
 for s in shots:
  if isinstance(s[1],int):plate(s[1])
  else:assert s[1]=='roller'
if __name__=='__main__':
 check()
 if 'preview' in sys.argv:
  out=Image.new('RGB',(900,960))
  for j,t in enumerate([1,3,6,7.1,8.4,9.5,10.5,11.9,13,15,17,19,21,22,23.4]):out.paste(frame(t).resize((180,320)),(j%5*180,j//5*320))
  opening(cfg,plate,size,0).save('title.jpg',quality=96)
  out.save('check.jpg',quality=95);quit()
 p=subprocess.Popen(f'ffmpeg -nostdin -y -v error -f rawvideo -pix_fmt rgb24 -s 720x1280 -r {fps} -i - -c:v libx264 -crf 16 -preset fast -threads 3 -g 24 -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 video.mp4'.split(),stdin=subprocess.PIPE)
 for i in range(lead+round(fps*end)):p.stdin.write(movie_frame(i).tobytes())
 p.stdin.close();assert p.wait()==0
