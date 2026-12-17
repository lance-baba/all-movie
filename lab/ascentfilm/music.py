"""40 seconds. 48 kHz, using the checked VSCO CC0 notes and the Tianque zither."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'heaven/score'))
import stage
import numpy as np
stage.T=np.arange(40*stage.sr)/stage.sr
for group in stage.parts:stage.parts[group]=np.zeros((len(stage.T),2))
from stage import *
# Local score time zero is the entrance to the bamboo grove.
def note(k,t,*args,**kw):stage.note(k,t+8,*args,**kw)
def zheng(t,*args,**kw):stage.zheng(t+8,*args,**kw)
def put(k,t,*args,**kw):stage.put(k,t+8,*args,**kw)

def chord(at,d,keys,g):
 for i,(voice,m) in enumerate(zip(['cb','vc','va','vn','vn'],keys)):
    note(voice,at+i*.01,m,d,g*(1-.075*i),swell=.27)
def roll(at,keys,g):
 for i,m in enumerate(keys):note('harp',at+i*.048,m,1.35,g)
def drum(t,g):
 note('bang',t,None,1.45,.107*g,ratio=.88)
 note('gu2',t+.017,None,1.15,.092*g,.37,ratio=.85)
 x=time(1.21)
 put('skin',t,sin(44*x-1.36*np.exp(-x*44))*sm(x,0,.01)*np.exp(-4*x),g*.061,0)
def breeze(at,d,lo,hi,g,pan):
 x=time(d)
 put('effects',at,noise(x,lo,hi)*np.sin(x/d*np.pi)**2,g,np.linspace(-pan,pan,len(x)))
# Mountain lane. The falling fifth returns in the brass over the roofs.
for i,m in enumerate([69,62,64,67,69,74,72,69]):
 zheng(-7.93+i*.92,m,.041,(-1)**i*.38,.18,1.88)
 note('fl',-7.81+i*.92,m,.82,.023,leg=i%4!=0)
for i in range(4):
 chord(-7.96+i*2,2,[38,45,50,57,64] if i%2==0 else [36,43,55,62,67],.013+.002*i)
breeze(-8,8,250,2400,.012,.21)
# Ground rhythm is phase-locked to the legs. Leave the first jump and the fall silent.
for i in range(-50,1):
 at=4+(i*np.pi+np.pi*.5-2.49)/12.94
 if at< -8 or 1.57<at<2.46:continue
 x=time(.22);amp=.055 if at<3.7 else .085
 hit=sin(86*x-.85*np.exp(-62*x))*np.exp(-27*x)+noise(x,87,404)*np.exp(-28*x)+.38*noise(x,1140,7800)*np.exp(-18*x)
 put('effects',at,hit*sm(x,0,.004),amp,(-1)**i*.21)
for at in [0,1.94]:
 for i,n in enumerate([50,57,62,64,69,71,69,64]):
    zheng(at+i*.242,n,.033 if i%2==0 else .018,(-1)**i*.33,duration=.98)
    if i%2==0:note('sp',at+i*.242,n-12,.21,.048)
chord(.08,3.77,[38,45,57,62,69],.022)
for t in [.01,1.45,2.54,3.91]:drum(t,.52)
breeze(0,4.4,390,3100,.009,-.39)
breeze(1.43,1.21,175,1640,.029,.65)
breeze(3.64,1.12,64,1220,.046,-.7)
zheng(4.02,81,.041,-.31,2,2.1)
x=time(1.6)
put('effects',4.87,sm(x,.0,1.38)*sm(x,1.57,1.42)*(.013*noise(x,94,1157)+.014*sin(133*x+330*x*x)),1,np.linspace(.74,-.32,len(x)))
note('cr',5.17,None,1.94,.039,ratio=1.04)
roll(5.97,[50,57,62,64,69,74,81,86],.048)
drum(6.39,1.21);note('bell',6.42,None,3,.036);note('cym',6.47,None,2.14,.029)
for j,keys in enumerate(([38,45,57,62,69],[34,41,53,62,65],[36,43,55,64,67],[33,40,52,57,64],[34,41,53,57,65],[36,43,55,60,67],[38,45,57,62,69])):
 at=6.4+1.6*j;chord(at,1.61 if j<6 else 3.72,keys,.043 if j<6 else .062)
 if j:drum(at,.63 if j<6 else 1.1)
 if j<6:
  for i in range(8):
   note('sp',at+i*.2,keys[0]+[12,19,12,24][i%4],.174,.033+.013*(i%3==0))
   if i%2:note('sv',at+i*.2,keys[3],.16,.026)
 else:
  roll(at,[50,57,62,69,74,76,81],.042)
 if j>=4:
  for k,m in zip(['tb','hn','hnp'],keys[:3]):note(k,at,m+12,1.54 if j<6 else 3.51,.036 if j<6 else .052,swell=.31)
for i,m in enumerate([74,76,77,81,79,77,74,69,72,74,76,79,81,76,73,69,74,77,81,86,84,81,79,76,81,81,79,77,74]):
 note('fl',6.42+i*.4,m,.407 if i<28 else 1.73,.04,leg=i>0,orn=-2 if i%4==0 else 0)
 if i>=16 and i%2==0:zheng(6.42+i*.4,m-12,.032,bend=.16)
for at,d,g in [(6.12,1.37,.042),(7.6,2.29,.037),(10.92,.81,.075),(12.36,1.56,.03),(15.01,1.31,.058)]:
 breeze(at,d,68,1130,g,.83)
breeze(6.48,13.52,76,476,.021,.25)
# The long breath dips as the animal passes from right to left.
breeze(16,16,42,620,.032,.37)
breeze(18.45,4.2,63,2080,.115,-.96)
x=time(3.45)
phase=2*np.pi*np.cumsum(72+19*np.sin(1.57*x)-9*x)/sr
voice=sum(np.sin(h*phase+.21*np.sin(x*21))*(1/h**.78) for h in range(1,10))
put('effects',18.92,(voice+.69*noise(x,72,413))*np.sin(np.pi*x/3.45)**2,.047,np.linspace(.86,-.89,len(x)))
note('gong',18.96,None,3.7,.052,ratio=.75)
for i,k in enumerate([[31,38,50,58,62],[34,41,53,62,65],[36,43,55,60,67],[38,45,57,62,69],[41,48,57,65,72],[36,43,55,64,67],[33,40,52,57,64],[38,45,57,62,69]]):
 at=19.2+i*1.6;d=1.6 if i!=7 else 1.45
 chord(at,d,k,.047)
 for a,m in zip(['tb','hn','hnp'],k[:3]):note(a,at,m+12,d,.042,swell=.31)
 if i!=1:drum(at,.73 if i<5 else 1.12)
 if i in (2,3,4,5,6):
  for n in range(8):
   note('sv',at+n*.2,k[3]+(7 if n%3==1 else 0),.16,.033)
   if not n%2:note('sp',at+n*.2,k[1],.16,.044)
 if i>=3:roll(at,k[2:]+[k[3]+12,k[4]+12],.038)
for j,m in enumerate([69,62,64,67,69,74,79,81,77,76,74]):
 note('fl',23.96+.64*j,m,.65,.042,leg=j>0)
breeze(23.11,2.93,225,2610,.052,.6)
note('cym',27.1,None,3.76,.034)
note('tree',27.74,None,3.29,.028)
note('gong',30.4,None,1.59,.038)
zheng(30.48,74,.055)
render(stems=False)
