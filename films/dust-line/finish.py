"""Finish the two shorts. Frame numbers include the 36-frame title."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageEnhance
from functools import lru_cache
import sys,json,os,numpy as np
d=Path(os.environ['D'])
out=d/'graded';out.mkdir(exist_ok=True)
cfg=json.load(open('profile.json'))
family=cfg['frames']==528
size=(720,1280)
def font(f,n):return ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto'+f+'CJK-Bold.ttc',n,index=2)
sub=font('Sans',44)
titlefont=font('Serif',121 if family else 118)
def ease(x):
 x=min(max(x,0),1);return x*x*(3-2*x)
@lru_cache(7)
def src(i):return np.asarray(Image.open(d/'frames'/f'{i:03}.ppm'),dtype='float32')
@lru_cache(4)
def develop(i):
 l,h=next((a,b) for a,b in cfg['cuts'] if a<=i<=b)
 a=src(i); acc=a.copy(); den=np.ones(a.shape[:2],'f')
 for j in (i-1,i+1):
  if not l<=j<=h:continue
  b=src(j);v=np.maximum(0,1-abs(b[:,:,1]-a[:,:,1])/(42 if family else 85))
  acc+=v[:,:,None]*b;den+=v
 im=Image.fromarray((acc/den[:,:,None]).astype('uint8')).filter(ImageFilter.GaussianBlur(.55 if family else .85))
 mask=Image.open(d/'frames'/f'{i:03}.pgm').filter(ImageFilter.MinFilter(5)).filter(ImageFilter.GaussianBlur(3))
 im=Image.composite(im.filter(ImageFilter.GaussianBlur(5)),im,mask)
 im=ImageEnhance.Color(im).enhance(.86 if family else .77)
 im=im.point([min(255,round(x*s+v)) for s,v in [(.962,1),(.986,2),(.994,7)] for x in range(256)])
 return im.resize(size,Image.Resampling.LANCZOS)
def grade(i):
 im=develop(i).copy()
 if i<36:
  im=Image.blend(im.filter(ImageFilter.GaussianBlur(2)),Image.new('RGB',size,'#1b1110'),.35)
  draw=ImageDraw.Draw(im)
  text='爸，笑一个' if family else '就差这一点'
  y=835 if family else 408
  for k,c in enumerate(text):
   u=ease((i+8-k*1.7)/11)
   p=(360+(k-2)*121,y+36*(1-u))
   draw.text((p[0]+2,p[1]+6),c,font=titlefont,anchor='mm',fill='#481f0d',stroke_width=3)
   draw.text(p,c,font=titlefont,anchor='mm',fill='#fff0c4',stroke_width=1)
 if family:
  for a,b,t in [(1.52,2.815,'爸，笑一个。'),(3.04,4.15,'笑了。'),(5.36,6.86,'您自己看。'),(15.12,16.67,'再来一张。')]:
   if a<=i/24<b:ImageDraw.Draw(im).text((360,1081),t,font=sub,anchor='mm',fill='#fff9ef',stroke_width=4,stroke_fill='#251922')
  for a,b,r in [(100,124,-2),(300,340,2),(502,528,-1)]:
   if a<=i<b:
    f=(i-a)/(b-a)
    still=develop(a)
    w=round(660-36*ease(f*2))
    picture=still.crop((0,193,720,1057)).resize((w,int(w*1.2)),Image.Resampling.LANCZOS)
    mat=Image.new('RGBA',(w+34,picture.height+80),'#fff6df')
    mat.paste(picture,(17,17));mat=mat.rotate(r*(.5+f),Image.Resampling.BICUBIC,expand=True)
    im=ImageEnhance.Brightness(still.filter(ImageFilter.GaussianBlur(22))).enhance(.42)
    im.paste(mat,((720-mat.width)//2,round(627-mat.height/2+f*14)),mat)
    if i<a+6:im=Image.blend(im,Image.new('RGB',size,'#fff7e0'),.96*(1-(i-a)/6)**2)
 if i>cfg['frames']-5:im=ImageEnhance.Brightness(im).enhance((cfg['frames']-i)/5)
 im.save(out/f'{i:03}.jpg',quality=96,subsampling=0)
for i in list(map(int,sys.argv[1:])) or range(cfg['frames']):grade(i)
