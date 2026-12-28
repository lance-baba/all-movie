import numpy as np,json
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageOps
from functools import lru_cache
cfg=json.load(open('layout.json'))
def font(n):return ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',n,index=2)
def ease(x):
 x=max(0,min(x,1));return x*x*(3-2*x)
def positions(k,t):
 c=cfg[k];w,h=c['object'];y=c['start'];goal=c['target'];x0,y0,w0,h0=c['fixed']
 obstacles=[(x0,y0,w0,h0)];res=[]
 for a,b,ret,_ in c['plans']:
  if t<a:break
  edge=max((Y+H for X,Y,W,H in obstacles if X<360+w/2 and X+W>360-w/2),default=0)
  stop=max(goal,edge+h/2);blocked=stop>goal
  cy=y+(stop-y)*ease((t-a)/(b-a))+ret*ease((t-b-.58)/1.25)
  if blocked:cy+=7*max(0,1-abs(t-b-.09)/.09)
  res.append((cy,blocked,edge,blocked and b<=t<b+.38))
  obstacles.append((360-w/2,cy-h/2,w,h))
 return res
def rect(d,b,r,fill,stroke=None,width=1):d.rounded_rectangle(b,r,fill,stroke,width)
def block(im,b,r,color,edge,depth=9):
 x,y,X,Y=map(round,b)
 sh=Image.new('L',im.size);rect(ImageDraw.Draw(sh),(x+6,y+14,X+9,Y+19),r,102)
 im.paste('#150e0b',(0,0,*im.size),sh.filter(ImageFilter.GaussianBlur(10)))
 d=ImageDraw.Draw(im)
 rect(d,(x,y,X,Y),r,edge)
 rect(d,(x,y,X,Y-depth),r,color,'#ffffff',2)
 return d
@lru_cache(None)
def bg(k):
 rng=np.random.default_rng(315)
 y,x=np.mgrid[:1280,:720]
 if k=='socket':
  f=1+.041*np.sin(y*.29+2*np.sin(x*.01+y*.04))+.12*np.sin(x*.012+y*.026)+rng.normal(0,.035,x.shape)
  im=Image.fromarray(np.clip(f[:,:,None]*[165,99,55],0,255).astype('uint8'))
  d=block(im,(172,96,548,880),56,'#f5e9d7','#b5a48f',20)
  rect(d,(213,600,507,837),30,'#eddfcd','#c6b59c',3)
  for i in [-1,1]:
   xx=360+i*43
   rect(d,(xx-9,614,xx+9,668),4,'#332a27')
   d.line((360+55*i,739,360+80*i,783),'#352c27',17)
  rect(d,(351,699,369,745),3,'#332a27')
  d=block(im,(220,194,500,569),44,'#fff8ed','#ccb8a6',24)
  rect(d,(327,271,393,374),16,'#e4d7c7','#f7ecdb',3)
  d.line((360,0,360,303),'#cebfae',32);d.line((357,0,357,303),'#fff7e9',24)
 else:
  im=Image.fromarray(np.uint8((.92+.08*np.cos(x*.009)+rng.normal(0,.012,x.shape))[:,:,None]*[151,186,185]))
  d=block(im,(31,105,689,742),39,'#d8ece8','#7d9d9c',22)
  for xx,yy,ww,hh,clr in [(70,155,650,369,'#bdd1cc'),(70,385,231,699,'#93b7ad'),(489,385,650,699,'#f1dac2')]:
   d=block(im,(xx,yy,ww,hh),22,clr,'#789692')
  for i in range(6):
   cx=123+i*94
   for j in range(2):
    cy=215+j*88;d.ellipse((cx-39,cy-40,cx+39,cy+40),fill='#71918b')
    d.ellipse((cx-34,cy-36,cx+33,cy+32),fill='#efbf87',outline='#ffe2ba',width=4)
  for cx,clr in [(150,'#ce4827'),(568,'#679040')]:
   for a in range(3):
    for b in range(2):
     xx=cx+60*b-30;yy=449+a*91
     d.ellipse((xx-31,yy-43,xx+32,yy+37),fill=clr,outline='#ffebcc',width=2)
     d.line((xx,yy-24,xx+9,yy-40),'#314c29',6)
  rect(d,(237,376,483,706),16,None,'#618c85',3)
 return im
@lru_cache(None)
def item(k):
 w,h=cfg[k]['object'];im=Image.new('RGBA',(w+52,h+56))
 mask=Image.new('L',im.size);rect(ImageDraw.Draw(mask),(30,28,w+30,h+30),30,115)
 im.paste('#20160e',(0,0,*im.size),mask.filter(ImageFilter.GaussianBlur(10)))
 d=ImageDraw.Draw(im);x=22;y=13
 rect(d,(x,y,x+w,y+h),32,'#bfae9d' if k=='socket' else '#50756b')
 rect(d,(x,y,x+w,y+h-14),32,'#fff6e8' if k=='socket' else '#b7ccad','#fff5e1',3)
 if k=='socket':
  rect(d,(x+62,y+91,x+162,y+126),17,'#988e85')
  rect(d,(x+66,y+94,x+158,y+123),14,'#211d1a')
  rect(d,(x+79,y+105,x+145,y+112),4,'#eee4db')
 else:
  rect(d,(x+13,y+13,x+w-13,y+h-27),25,'#92a98a','#657d63',4)
  rect(d,(x+23,y+25,x+w-23,y+h-38),19,'#f8edda','#e7ecdb',3)
  rng=np.random.default_rng(53)
  for i in range(470):
   u=x+rng.integers(33,w-36);v=y+rng.integers(34,106)
   d.ellipse((u,v,u+10,v+5),'#fff8eb','#ecd8be')
  rect(d,(x+26,y+114,x+w-26,y+h-40),13,'#bb631e')
  for i in range(33):
   u=x+rng.integers(32,w-58);v=y+rng.integers(118,208)
   rect(d,(u,v,u+25,v+22),6,['#e99128','#f6b744','#de6f17'][i%3],'#ffbb54')
 return im
def render(k,t):
 im=bg(k).copy();w,h=cfg[k]['object']
 for cy,blocked,edge,touch in positions(k,t):
  ob=item(k);im.paste(ob,(int(360-w/2)-22,round(cy-h/2)-13),ob)
  d=ImageDraw.Draw(im)
  if touch:d.line((278,edge,442,edge),'#fa4722',11)
 d=ImageDraw.Draw(im)
 txt=cfg[k]['labels'][int(t>=cfg[k]['plans'][-1][1])]
 rect(d,(152,980,568,1066),26,'#1b3434')
 d.text((360,1018),txt,anchor='mm',font=font(39),fill='#ffdc86')
 d.text((360,1130),'俯视示意  ·  '+('未通电' if k=='socket' else '单层空间'),anchor='mm',font=font(27),fill='white',stroke_width=2,stroke_fill='#38322c')
 return im
