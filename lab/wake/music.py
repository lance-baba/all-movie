"""Fire over water. A 37 s cue using verified CC0 VSCO notes and synthesis."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'heaven/score'))
import stage
import numpy as np
stage.T=np.arange(37*stage.sr)/stage.sr
for group in stage.parts:stage.parts[group]=np.zeros((len(stage.T),2))
from stage import *
def string(at,d,keys,g):
 for i,(k,m) in enumerate(zip(['cb','vc','va','vn','vn'],keys)):
  note(k,at+i*.009,m,d,g*(1-i*.082),swell=.28)
def rush(at,d,g,lo,hi,w):
 x=time(d)
 put('effects',at,noise(x,lo,hi)*np.sin(x*np.pi/d)**1.8,g,np.linspace(-w,w,len(x)))
def drum(t,g):
 note('bd',t,None,1.6,.094*g,ratio=.9)
 note('gu2',t+.024,None,.76,.072*g)
 x=time(1.5)
 put('skin',t,sin(50*x-.91*np.exp(-53*x))*np.exp(-5*x)*sm(x,0,.014),.065*g,0)
def sparks(t,notes,gap):
 for i,m in enumerate(notes):
  zheng(t+gap*i,m,.025,(-1)**i*.46,.1)
def bell(t,m,g,w):
 x=time(2.9)
 y=sum(sin(440*2**((m-69)/12)*r*x)*np.exp(-x*(2+r*.54))/r for r in (1,2.01,2.72,4.14))
 put('metal',t,y*sm(x,0,.003),g,w)
D=[38,45,50,57,64];C=[36,43,52,55,62];B=[34,41,50,57,65];G=[31,43,50,58,65]
# Three notes open and return in augmentation over the cloud city.
note('gong',0,None,3.5,.04,ratio=1.16)
for i,m in enumerate([62,69,74]):
 zheng(.095+.57*i,m,.062,.36*(-1)**i,.33)
 note('fl',.14+.57*i,m,.51,.019,leg=i!=0)
for i,ch in enumerate([D,C,B,G]):
 string(.02+i*2,2.04,ch,.017+.004*i)
 for j in range(8):
  m=ch[[1,2,3,2,4,2,3,2][j]]
  note('sp',i*2+.25*j,m,.24,.017+.004*i)
  if i>0:note('sv',i*2+.25*j,m+12,.24,.011+.003*i)
for t in [1.88,3.54,5.16,6.57,7.02,7.37]:drum(t,.6)
for i,m in enumerate([62,65,67,69,72,74,77,76,74]):
 note('hn',3.58+i*.49,m-12,.48,.038)
 note('vn',3.58+i*.49,m,.49,.026,leg=True)
for t in (1.88,3.54,5.16,6.57):
 rush(t-.14,.59,.038,89,540,-.5)
 rush(t-.53,1.1,.029,340,8500,.85)
 sparks(t,[69,74,76,81],.054)
rush(0,9,.021,80,820,-.42)
# Two separate wakes and a moving front of lantern bells.
rush(7.31,1.71,.093,38,387,.52)
drum(8.16,1.4)
note('cr',8.18,None,3.31,.058)
for s in [-1,1]:
 rush(8.19,4.29,.052,270,6200,s*.89)
 rush(8.22,2.39,.059,53,771,s*.81)
 for j in range(10):
  bell(8.56+j*.17+rng.uniform(-.09,.09),[81,86,88,91,93][j%5],.031,s*(.19+.065*j))
for i,ch in enumerate([D,C,B]):
 t=8.21+i*1.64
 string(t,1.72,ch,.033)
 note('hn',t,ch[3],1.59,.043)
 note('tb',t,ch[1],1.52,.033)
 sparks(t,[62,69,74,76,81],.127)
rush(11.94,2.71,.044,69,2600,.73)
# Falling feather. Distant pulse and a brief breath before the lid opens.
for j in range(4):
 at=13.28+j*1.87
 drum(at,.4+j*.07)
 note('cb',at,33,1.7,.021)
 note('vc',at,[50,48,45,40][j],1.55,.021)
 zheng(at+.14,[81,76,74,69][j],.022,-.49,.48)
 bell(at+.5,88-2*j,.017,.62)
 rush(at-.2,1.78,.022,225,5210,(-1)**j*.76)
rush(16.4,4.48,.033,48,445,.4)
# Whale call, with a delayed, quieter upper partial.
for at,d,f,g in [(19.44,2.13,66,.049),(21.63,5.53,48,.127),(29.4,5.7,61,.057)]:
 x=time(d);u=x/d
 phase=np.cumsum(f*(1+.61*sm(u,.01,.38)-.72*sm(u,.48,.96)+.026*sin(3.2*x)))/sr
 env=sm(u,0,.22)*sm(u,1,.54)
 call=(sin(phase)+.62*sin(2*phase+.07*sin(3*x))+.28*sin(3.01*phase)+.12*sin(5.04*phase)+.19*noise(x,68,226))*env
 put('effects',at,call,g,-.16)
 put('effects',at+.29,call,g*.37,.56)
bell(21.48,74,.064,.32)
note('gong',22.07,None,5,.046,ratio=.81)
string(22.13,3.68,D,.031)
note('breath',22.62,74,2.41,.022)
for i,ch in enumerate([B,C,G,D]):
 at=25.94+2.4*i
 string(at,2.43,ch,.043)
 drum(at,.9)
 note('cym',at,None,2,.032)
 for j,m in enumerate([ch[1],ch[2],ch[3],ch[4],ch[3],ch[2]]):
  note('harp',at+j*.399,m+12,1.25,.023)
 for j,m in enumerate([[62,69],[72,76],[74,77],[76,74]][i]):
  note('hn',at+1.2*j,m-12,1.23,.052)
  note('vn',at+1.2*j,m,1.21,.032,leg=True)
  note('fl',at+1.2*j,m+12,1.16,.017)
rush(24.36,10.22,.024,125,1900,.61)
for i in range(13):
 x=time(.72);ph=np.cumsum((930+510*sm(x,0,.14)-390*sm(x,.21,.68))*(1+.06*sin(21*x)))/sr
 put('effects',29+rng.uniform(0,6),sin(ph)*sm(x,0,.1)*sm(x,.72,.22),.004,rng.uniform(-.75,.75))
sparks(35.31,[62,69,74,81],.12)
# Bronze strike synced to the lower lip, followed by wing beats.
x=time(5.6)
y=sum(sin(97.999*r*x)*np.exp(-x*(.72+.19*r))*g for r,g in [(1,1),(1.006,.38),(2.04,.43),(2.68,.28),(4.18,.24),(6.34,.17),(8.8,.13)])
put('metal',15.30,y*sm(x,0,.006),.099,-.12)
put('metal',15.59,y*sm(x,0,.08),.031,.41)
note('gong',15.28,None,4.2,.052,ratio=.88)
for i in range(7):
 rush(15.63+i*.166,.41,.031,220,2350,.76*(-1)**i)
render(stems=False)
