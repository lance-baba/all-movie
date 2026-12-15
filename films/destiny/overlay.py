from PIL import Image,ImageDraw,ImageFont
from functools import lru_cache
from math import sin,cos,exp,pi
from pathlib import Path
import sys,json,os,bisect
from story import lines
W,H=432,768
B=Path(os.environ['D'])
marks=[float(i.split()[0]) for i in Path(__file__).with_name('cuts.txt').read_text().splitlines()]+[192]
fps=int(sys.argv[1])
A='#fcb577'; C='#93e3ff'; white='#fff7e8';R='#ff7048'
@lru_cache(None)
def font(s,k):
 if k=='m':return ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf',s)
 return ImageFont.truetype('/usr/share/fonts/opentype/noto/Noto'+('Serif' if k=='t' else 'Sans')+'CJK-'+('Regular' if k=='r' else 'Bold')+'.ttc',s,index=2)
@lru_cache(320)
def caption(txt,s,col,k,shadow):
 f=font(s,k)
 a,b,c,d=f.getbbox(txt)
 im=Image.new('RGBA',(c-a+12,d-b+12))
 dr=ImageDraw.Draw(im)
 dr.text((6-a,6-b),txt,font=f,fill=col,stroke_width=shadow,stroke_fill=(4,11,19,192))
 return im
def text(x,y,txt,s=16,col=white,k='r',shadow=1):
 m=caption(txt,s,col,k,shadow)
 im.paste(m,(round(x-m.width/2),round(y-m.height/2)),m)
def cross(x,y,w,c=C):
 d.line((x-w,y,x+w,y),c,1);d.line((x,y-w,x,y+w),c,1)
def ring(x,y,r,c):
 d.ellipse((x-r,y-r,x+r,y+r),outline=c,width=1)
def edges(cx,cy,w,h,c=C):
 for x in [-1,1]:
  for y in [-1,1]:
   a,b=cx+x*w,cy+y*h
   d.line((a-12*x,b,a,b,a,b-12*y),c,2)
def dial(x,y,r):
 for j in range(80):
  z=j*pi/40;l=8 if j%5==0 else 3
  d.line((x+r*cos(z),y+r*sin(z),x+(r+l)*cos(z),y+(r+l)*sin(z)),C if l>4 else '#467388',1)
def header(j,en):
 text(216,118,'・  '+en+'  ・',13,C,'m')
 text(216,160,j,26,white,'t')
def wave(a,y,kind,co):
 points=[]
 for j in range(353):
  pos=j/352
  q=pos-a
  h=(sin(331*q)+.34*sin(809*q)+.48*sin(166*q))
  if kind==1:v=sin(pos*22+2*a)*exp(-12*abs(q))*11
  elif kind==2:v=sin(22*pos)*(13 if y<300 else 31)*exp(-1.8*abs(q))
  else:v=.7
  points.append((40+j,y+h*v))
 d.line(points,co,2)
def draw(n):
 global im,d
 t=(n+.5)/fps;k=bisect.bisect_right(marks,t)-1
 p=(t-marks[k])/(marks[k+1]-marks[k])
 d=ImageDraw.Draw(im)
 # Cockpit readouts are diegetic, with the same radio display on return.
 if k in (0,2,9,31,12):
  header('轨道控制中心' if k!=12 else '变轨模拟','EARTH   /   COMMS' if k!=12 else 'NAV   /   SOLUTION')
  edges(216,342,189,118);dial(216,342,92)
  for y in [243,271,299,327,355,383,411,439]:
   for x in range(42,400,18):d.point((x,y),fill='#688794')
  if k==12:
   text(216,339,'23 : %02d'%(59-int(p*4)),53,A,'m')
   text(216,493,'剩余窗口   /   分 · 秒',16,A)
  else:
   q=k==31 and t>123.4
   wave(p,345,2 if q else 1 if k==0 else 0,C if q or k==0 else R)
   text(216,495,'未知信号' if q else '呼叫中' if k==0 else '未收到应答',22,A if q else C if k==0 else R,'b')
   if k==9:text(216,542,'+ %05.2f  s'%min(5,t-34.3),20,C,'m')
   if k==2:text(216,542,'1 800 000   km',17,C,'m')
   if k==31 and q:text(216,542,'RX     01  /  02',15,C,'m')
   if k==0:text(216,542,'TX    01    /    EARTH',15,C,'m')
 if k in (1,20,22,23,24,25,7,17,27):
  edges(216,360,189,229)
  for j in range(15):
   for x in [26,405]:d.line((x,174+j*26,x+(-1 if x>200 else 1)*(8 if j%4==0 else 3),174+j*26),'#9dbac2')
 if k==9:
  # Last five seconds of outgoing calls accumulate in real time.
  for j in range(5):
   x=88+j*64
   co=R if t-34.3>j+1 else '#2f4d62'
   d.rectangle((x-24,423,x+24,431),fill=co)
  if t>37.14:
   text(216,211,'最后一次通话　 /　 祝你们新婚快乐',16,A,'r')
 if k==1:text(216,109,'地球时间   /   最后通信   −10 min',14,C)
 if k==3:text(216,158,'蜜月航行　 /　 第 20 天',17,A)
 if k in (5,6):
  text(216,116,'雷达接触　 /　 50 km' if k==5 else '目标直径　 /　 10 km',17,white)
  if k==5:edges(215,376,141,137,A)
 if k in (7,17,27):
  ok=k==17
  col=C if ok else R
  text(216,105,'地球捕获　 /　 58 037 km' if ok else '预计撞击　 /　 18 天后' if k==7 else '原定撞击轨迹',18,col,'b')
  def point(z):
   if ok:return (216+181*cos(2*pi*z),365+195*sin(2*pi*z))
   return (49+204*z,156+242*z)
  for j in range(50):
   if j%2==0:d.line((*point(j/50),*point((j+1)/50)),col,2)
  x,y=point(p if ok else min(1,p*1.43))
  d.ellipse((x-5,y-5,x+5,y+5),fill=col)
  if not ok:
   ring(253,398,13+8*sin(12*t),R);cross(253,398,20,R)
   text(255,443,'墨西哥湾',17,white,'b',2)
 if k==10:
  text(216,150,'动力单元　 /　 02',18,white)
 if k==18:text(216,150,'动力单元　 /　 01',18,A)
 if k==16:text(216,130,'撞击坑　 /　 3 km',17,A)
 if k in (20,22,23,24,25):
  if k in (20,22):
   y=round(159+389*p);d.line((32,y,400,y),C,1)
   text(216,104,'海岸线　 /　 无法定位' if k==20 else '古地理数据库　 /　 匹配中',16,C)
  if k==23:
   text(216,185,'地 球　 /　 白 垩 纪 晚 期',20,A,'b',2)
   text(216,535,'− 65 000 000 Y',24,white,'m',2)
  if k==24:text(216,195,'6,500 万年前？',29,white,'t')
  if k==25:
   text(216,355,'当 前 年 代',16,A,'r',2)
   text(216,414,'白 垩 纪',42,white,'t',3)
 if k==21:
  # Ghost of the present-day American coastline on top of the projected scan.
  coast=[(32,141),(98,161),(117,184),(167,161),(211,181),(221,222),(276,234),(259,267),(216,294),(211,332),(197,307),(171,309),(161,340),(189,351),(211,343),(213,366),(246,380),(293,388),(307,408),(356,425),(313,478),(303,516),(257,562),(245,592),(226,559),(230,469),(192,411),(206,379),(182,369),(144,363),(111,339),(88,289),(60,247),(41,206),(32,141)]
  a=sin(3.14159*p)
  outline=[(x+round(14*a),y) for x,y in coast]
  d.line(outline,fill='#4b1d1a',width=4)
  d.line(outline,fill='#ffad73',width=2)
  text(216,106,'现代海岸线  /  轮廓对照',16,A,'b',2)
  if p>.38:text(216,411,'无法重合',21,white,'b',2)
 if k==44:
  d.rounded_rectangle((27,70,405,235),12,fill='#101d2a')
  for j in [0,1]:
   text(216,96+74*j,['返航时截获的信号','当前海面声源'][j],14,white)
   wave(p,132+74*j,2 if j else 2,[C,A][j])
 if k==48:text(216,134,'地 球 卫 星　 /　 58 037 km',16,A)
 if k==52:
  text(216,323,'命　运',55,white,'t')
  text(216,385,'D   E   S   T   I   N   Y',13,A,'m')
  text(216,464,'据刘慈欣同名小说改编',15,white)
  text(216,506,'ALL MOVIE    /    03:12',12,C,'m')
 for i,(at,s,line) in enumerate(lines):
  if t<at-.05:break
  stop=min(lines[i+1][0]-.095 if i+1<len(lines) else 190,at+max(1.25,lens[i]+.19))
  if t>stop:continue
  words=line.split('/')
  if len(words)==1 and len(line)>15:words=[line[:8],line[8:]]
  y=635-(len(words)-1)*17
  if s!=10:text(216,y-32,{3:'爱 玛',0:'飞 船 电 脑',9:'船 长  ·  译'}[s],15,C if s==0 else A,'b',2)
  for j,txt in enumerate(words):text(216,y+j*35,txt,min(26,366//len(txt)),white,'b',2)
def readlines():
 return [z[1]-z[0] for z in json.loads((B/'lines.json').read_text())]
lens=readlines()
if len(lens)==44:lens.extend(z[1]-z[0] for z in json.loads((B/'end.json').read_text()))
memory=[]
for n in range(192*fps):
 a=sys.stdin.buffer.read(W*H*3)
 assert len(a)==W*H*3
 im=Image.frombytes('RGB',(W,H),a)
 sec=n/fps
 if 11.65<=sec<13.15 or 56.12<=sec<57.12:
  memory.append(im.copy())
 if 187.5<=sec<190:
  j=int(round((sec-187.5)*fps))
  flash=memory[round(1.5*fps)+j] if j<fps else memory[j-fps]
  im=Image.blend(im,flash,min(1,j/5,max(0,(190-sec)*5)))
 draw(n)
 sys.stdout.buffer.write(im.tobytes())
