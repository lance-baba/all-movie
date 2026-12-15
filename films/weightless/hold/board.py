"""A dialogue-free, portrait pencil test. All positions in storyboard points."""
from PIL import Image, ImageDraw
from math import sin,cos,pi
import random,sys,os
from story import cuts
S=2
ink='#17243a';gold='#ffd142';white='#fff9e9';red='#ea4838';skin='#ffbc88';hair='#342136'
def L(points,c,w):
 d.line([(round(x*S),round(y*S)) for x,y in points],c,round(w*S),joint='curve')
def P(points,c):
 d.polygon([(round(x*S),round(y*S)) for x,y in points],c)
def E(x,y,r,h,c):
 d.ellipse(((x-r)*S,(y-h)*S,(x+r)*S,(y+h)*S),c)
def sat(a):return min(1,max(0,a))
def smooth(x):
 a=sat(x);return a*a*(3-2*a)
def mix(a,b,v):return a+(b-a)*v
def man(g,x,y,z=1,a=0,m='look',hands=None,fire=1):
 col,shadow=(gold,'#dc721e') if g else (red,'#982237')
 def q(X,Y):return x+z*(X*cos(a)-Y*sin(a)),y+z*(X*sin(a)+Y*cos(a))
 def e(X,Y,r,h,c):
  if a==0:E(*q(X,Y),r*z,h*z,c)
  else:P([q(X+r*cos(i*pi/12),Y+h*sin(i*pi/12)) for i in range(24)],c)
 def l(ps,c,w):L([q(*o) for o in ps],c,max(1,w*z))
 def p(ps,c):P([q(*o) for o in ps],c)
 def limb(ps,c,w):
  l(ps,c,w)
  for pt in ps:e(*pt,w/2,w/2,c)
 for j in [-1,1]:
  h=10*j;f=h*1.5+(7*sin(t*5) if j==1 else 0)
  limb([(h,11),(h,34),(f,56)],ink,16)
  l([(h+3,11),(h+3,34),(f+3,55)],'#465975',5)
  if fire:
   k=(31+sin(t*27+j)*5)*fire
   for r,co,frac in [(9,'#3ad7ff',1),(5,white,.73)]:
    p([(f-r,63),(f+sin(t*24)*2,67+frac*k),(f+r,63)],co)
  limb([(f,53),(f,60),(f+5*j,60)],shadow,16)
  l([(f-9,65),(f+9,65)],'#92fffc' if fire else '#060d23',5)
  l([(f-7,53),(f+7,53)],col,5)
 e(0,3,24,28,shadow);e(0,-3,23,26,col)
 l([(0,-17),(0,19)],white,2);l([(-19,16),(19,16)],ink,6)
 for j in [-1,1]:
  wrist=(j*34,28) if not hands else hands[int(j>0)]
  arm=[(j*17,-13),((j*29+wrist[0])*.5,(wrist[1]-4)*.5),wrist]
  limb(arm,shadow,16);limb([(xx-1,yy-2) for xx,yy in arm],col,12)
  e(*wrist,9,10,ink)
 r=29 if g else 25
 if g:
  for j in [-1,1]:
   e(j*29,-56,12,13,hair);e(j*24,-56,4,7,red)
 e(0,-47,r+2,r+1,hair);e(0,-43,r-2,r-3,skin)
 e(-7,-60,19,7,hair);e(14,-60,11,8,hair)
 if not g:
  p([(-22,-38),(-13,-30),(0,-33),(13,-30),(22,-38),(18,-24),(7,-18),(-8,-18),(-19,-25)],hair)
 for j in [-1,1]:
  X=j*10
  l([(X-5*j,-51+(4 if m=='set' else -2)),(X-j*5,-52)],hair,2.7)
  if m in ('fear','sleep','joy'):
   l([(X-5,-42),(X,-40 if m=='sleep' else -45),(X+5,-42)],ink,2)
  else:
   e(X,-42,6,7,white)
   e(X+(3 if m=='right' else -2 if m=='left' else 0),-42+(3 if m=='shock' else -3 if m=='up' else 0),3.8,4.6,ink)
   e(X-1,-44,1,1,white)
  if g:e(j*18,-35,4,1.5,'#f88268')
 if m in ('shock','fear','up'):e(0,-29,4,5,hair if g else '#ff9974')
 else:l([(-5,-31),(0,-28 if m in ('joy','right','left') else -31),(5,-31)],hair if g else skin,2)
 if m=='shock' and g:e(12,-31,2,4,'#c1f2ff')
def sky():
 night=smooth((t-17)/4)*(1-smooth((t-50)/10))
 grad=Image.new('RGB',(1,3))
 grad.putdata([(14,73,126),(104,200,219),(255,224,166)])
 dusk=Image.new('RGB',(1,3));dusk.putdata([(8,13,36),(43,64,98),(146,175,192)])
 return Image.blend(grad,dusk,night).resize((360*S,640*S))
def world():
 E(285,125,54,54,'#fff2bb' if t<20 or t>58 else '#8b99ac')
 for i in range(28):
  x=(i*161-14*t)%630-130;y=(i*43+25-(t*112 if 26<t<50 else 0))%510-36
  c=('#edf3de' if i%2 else '#c2e1de') if t<19 or t>58 else ('#526785' if i%2 else '#34496a')
  for j in range(4):E(x+j*29,y+sin(i*j)*8,46,10+j*2,c)
 if t<19 or t>=52.2:
  for j in range(2):
   P([(-20,600)]+[(i,416+j*52+sin(i*.037+j+t*.45)*31+sin(i*.1)*10) for i in range(0,390,15)]+[(390,600)],['#639fa7','#296485'][j])
 if 19<t<26 or 37<t<53:
  for i in range(65):
   x=(i*83)%360;y=(i*187+int(t*(420 if t<26 else -690)))%680
   L([(x,y),(x-3,y+19)],'#98b8cc',.8)
def water(y,rocks=0):
 P([(0,y),(360,y),(360,660),(0,660)],'#137992')
 for i in range(42):
  x=(i*73-45*t)%440-70;v=y+5+i*3+sin(i+t*8)*3
  L([(x,v),(x+34,v)],'#60ced0',2)
 if rocks:
  for x,h in [(48,49),(286,75),(174,105)]:
   X=x+rocks-1
   P([(X-49,y+12),(X-27,y-35),(X,y-h),(X+37,y-16),(X+62,y+12)],ink)
   P([(X-49,y+12),(X-27,y-35),(X,y-h),(X-12,y+10)],'#586782')
   L([(X-45,y+10),(X+27,y+8)],white,3)
def meadow(y):
 P([(0,y),(360,y-4),(360,640),(0,640)],'#43816a')
 for i in range(126):
  x=i*127%361;Y=y+(i*13)%210
  L([(x,Y),(x+6,Y-14)],'#89b967',2)
  if i%6==0:E(x+6,Y-15,4,3,white)
 L([(196,y),(193,y-33)],'#518642',4)
 for j in range(6):E(193+cos(j)*7,y-35+sin(j)*7,5,5,white)
 E(193,y-35,5,5,gold)
def pair(x,y,z,m='joy',f=1):
 man(0,x-60*z,y,z,0,'right' if f or t>=57 else 'sleep',[(-52,-8),(60,0)],f)
 man(1,x+48*z,y,.8*z,0,m,[(-60,0),(56,-23)],1)
def bolt(x,y):
 pts=[(270,-10)]
 for i in range(1,14):pts.append((mix(270,x,i/14)+(-1)**i*(i%3+1)*9,y*i/14))
 pts.append((x,y));L(pts,'#80c6fe',12);L(pts,white,5)
def reach(v,held):
 h=153-159*smooth(v) if held else 153-93*sin(pi*v)
 for j,c in [(1,red),(-1,gold)]:
  X=180-j*h*.63;Y=311+j*h
  if j>0: X=159; Y=334
  L([(180-j*177,311+j*360),(X,Y)],ink,64)
  L([(180-j*177,311+j*360),(X,Y)],c,53)
  L([(X-j*26,Y+j*51),(X-j*17,Y+j*34)],white,52)
  E(X,Y,25,33,ink)
  for k in range(4):L([(X+10*k-18,Y),(X+10*k-18+j*12,Y-j*(31+4*sin(k)))],skin,8)
  if held and v>.82 and j<0:
   for r in range(4):L([(134,343+r*8),(161,353+r*8),(177,343+r*8)],skin,7)
def frame(i):
 global t,d
 now=i/12
 t=now if now<6 or now>=53 else 6+(now-6)*1.75 if now<10 else now+3 if now<47 else 50+(now-47)*.5
 k=max(j for j,q in enumerate(cuts) if t>=q[0])
 u=(t-cuts[k][0])/((cuts[k+1][0] if k+1<len(cuts) else 60)-cuts[k][0])
 v=smooth(u);j=sin(t*5)
 im=sky();d=ImageDraw.Draw(im);world()
 if k==0:
  man(1,180+3*j,484,5.1-.42*v,0,'fear',[(-39,-21),(39,-21)])
 elif k in (1,2,3,4):
  meadow(470)
  h=0 if k==1 else smooth(u*2) if k==2 else 1
  lift=37 if k<2 else 37*(1-smooth(u*3)) if k==2 else 92*sin(pi*u) if k==3 else 70*v
  man(0,96,369-h*78,1.46,0,'right',[(-47,4),(66,-14 if k==1 else 23 if k==4 else -4)],h)
  man(1,258 if k!=4 else 258-6*v,389-lift+3*j,1.15,.12*j if k==3 else 0,'fear' if k==1 or k==3 and u>.53 else 'left',[(-53,-35 if k!=4 else -55+59*v),(45,-6)],(1 if k!=2 else 0) if k!=3 else 1-u)
 elif k==5:
  water(500);P([(-10,412),(150-400*u,412),(65-400*u,650),(-10,640)],'#285354')
  pair(143+53*v,371-157*v+5*j,1.24-.36*v)
  if u>.28:
   for n in range(6):E(354-116*u+n*28,19+n%2*6,56,32+40*u,'#253859')
   if .61<u<.86:bolt(296,125)
 elif k==6:man(0,182,481,4.35,0,'up')
 elif k==7:
  water(510,1);pair(157,265,1.12,'shock')
  if u>.36:bolt(90,110+90*v)
 elif k==8:
  man(0,108,261+74*v,1.35,.8*v,'sleep',[(-40,25),(38,19)],1-v)
  man(1,237+67*v,235-30*v,1,0,'shock')
  if u<.69:bolt(120,299+52*v)
  if abs(u-.24)<.04 and u<.59:im=Image.blend(im,Image.new('RGB',im.size,white),.62)
 elif k==9:
  man(0,182,23,5.13,0,'sleep',None,max(0,.5-u*1.9))
  if u>.28:
   for n in range(18):
    w=(u*2+n*.12)%1
    E(104+n%2*146+sin(n)*18+w*25,378-w*167,10+w*17,13+w*18,'#2b3449' if n%2 else '#475368')
   for n in range(17):E(180+sin(n)*104,360+(n*27+t*250)%168,2,4,gold)
 elif k==10:man(0,180,203+183*v,2.28,-.18-.66*u,'sleep',[(-30,44),(38,39)],0)
 elif k==11:man(1,180,468,4.55+v*.41,0,'shock',[(-33,14),(29,-23)])
 elif k in (12,16):
  late=k==16
  water(563,1)
  man(0,172, (360 if late else 222)+u*55,.54,1.8+.3*u,'sleep',None,0)
  man(1,225,(236 if late else 78)+u*(91 if late else 18),.44,3 if late else 0,'set' if late else 'shock',None,1)
 elif k==13:man(1,180,276,2.59,0,'shock' if u<.46 else 'set',[(-31,21),(31,21)],.46+v)
 elif k in (14,17):
  man(1,180,204+v*155,1.49 if k==14 else 2.36,pi*(v if k==14 else 1),'set',[(-20,28),(42,-61) if k==14 else (21,27)],1+v*2)
 elif k in (15,18):reach(u if k==15 else min(1,u*1.5),k==18)
 elif k==19:
  # World-space grip stays fixed across the rotation. Boots visibly brake the fall.
  roll=smooth(u/.49); lift=smooth((u-.37)/.46)
  X=176+27*lift
  Y=213+161*smooth(u/.63)-88*lift
  water(560-52*lift,1-410*smooth((u-.62)/.38))
  a=-1.12*(1-smooth((u-.22)/.69))
  man(0,X-60*cos(a),Y-60*sin(a),1,a,'sleep',[(-23,36),(60,0)],0)
  a=2.48*(1-roll)
  dx,dy=-42-10*roll,29*(1-roll)
  W=((dx*cos(a)+dy*sin(a))/.86,(-dx*sin(a)+dy*cos(a))/.86)
  man(1,X-dx,Y-dy,.86,a,'set',[W,(51,-21)] if a<.92 else [(-32,14),W],1+1.9*sin(pi*u))
  for n in range(27):
   f=(t*3+n*.17)%1
   E(X+52+sin(n)*(18+41*f),Y+68+124*f,2,4,'#c4fbfe') if .42<u<.81 else None
 elif k==20:
  water(479);pair(181,326+6*j,1.29,'shock',0)
  for n in range(38):E(238+sin(n)*(n*2),478-abs(sin(t*6+n))*n,3,4,white)
 elif k==21:man(0,175,472,4.65,0,'sleep' if u<.36 else 'right',None,0)
 else:
  water(497);pair(164+26*u,355-165*v,1.36-.56*v,'joy',0)
 return im.resize((360,640),Image.Resampling.LANCZOS)
if __name__=='__main__':
 for i in range(720):sys.stdout.buffer.write(frame(i).tobytes())
