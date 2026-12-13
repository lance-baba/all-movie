"""Resolve the 24 fps shot sequence at phone aspect. Work in the render cache."""
import os,json,sys,time
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageChops,ImageFilter,ImageEnhance
import numpy as np
d=Path(os.environ["D"])
out=d/'graded'
out.mkdir(exist_ok=True)
profile=json.load(open('profile.json'))
script=json.load(open('../hug-motion/story.json'))
fontroot='/usr/share/fonts/opentype/noto/Noto'
captions=ImageFont.truetype(fontroot+'SansCJK-Bold.ttc',42,index=2)
def opacity(x):
 x=max(0,min(1,x))
 return x*x*(3-2*x)
def title(im,i):
 im=im.filter(ImageFilter.GaussianBlur(6))
 im=Image.blend(im,Image.new("RGB",im.size,(37,17,23)),.56)
 layer=Image.new("RGBA",im.size)
 pen=ImageDraw.Draw(layer)
 font=ImageFont.truetype(fontroot+'SerifCJK-Bold.ttc',157,index=2)
 for j,c in enumerate(script['title']):
  u=opacity((i-1.38*j+2)/6)
  xy=(360,369+168*j+36*(1-u))
  pen.text(xy,c,font=font,anchor='mm',fill=(255,240,204,int(255*u)))
 return Image.alpha_composite(im.convert('RGBA'),layer).convert('RGB')
def frame(n):
 a,b=next((a,b) for a,b in profile['cuts'] if a<=n<=b)
 f=d/'frames'/('%03d.ppm'%n)
 im=Image.open(f).convert('RGB')
 assert im.size==(450,800)
 # A small bilateral temporal window, clamped at the cuts.
 rgb=np.array(im,dtype=np.float32)
 resolved=rgb.copy()
 weights=np.ones(rgb.shape[:2],np.float32)
 for j in [n-1,n+1]:
  if a<=j<=b:
   v=np.array(Image.open(d/'frames'/('%03d.ppm'%j)),dtype=np.float32)
   q=np.maximum(0,1-np.max(abs(rgb-v),axis=2)/37)
   resolved+=v*q[:,:,None]
   weights+=q
 im=Image.fromarray((resolved/weights[:,:,None]).astype('uint8'))
 im=im.filter(ImageFilter.GaussianBlur(.55))
 mask=Image.open(f.with_suffix('.pgm')).filter(ImageFilter.MinFilter(5)).filter(ImageFilter.GaussianBlur(2.5))
 im=Image.composite(im.filter(ImageFilter.GaussianBlur(3.8)),im,mask)
 im=ImageEnhance.Color(im).enhance(.92)
 im=im.point([min(255,round(x*scale+bias)) for scale,bias in [(.97,1),(.994,1),(1.02,5)] for x in range(256)])
 im=im.resize((720,1280),Image.Resampling.LANCZOS)
 if n<36:im=title(im,n)
 else:
  t=n/24-1.5
  for start,end,_,line in script['lines']:
   if start<=t<=end:
    pen=ImageDraw.Draw(im)
    pen.text((360,1092),line,font=captions,fill='#fff9ef',anchor='mm',stroke_width=4,stroke_fill='#251922')
 if n>618:im=ImageEnhance.Brightness(im).enhance((624-n)/6)
 im.save(out/('%03d.jpg'%n),quality=97,subsampling=0)
if __name__=='__main__':
 for i in range(624) if len(sys.argv)==1 else map(int,sys.argv[1:]):
  if os.getenv('FOLLOW'):
   f=d/'frames'/('%03d.pgm'%min(623,i+1))
   for _ in range(120):
    if f.exists() and f.stat().st_size>=360015:break
    time.sleep(.5)
   else:raise RuntimeError('missing '+str(f))
  frame(i)
