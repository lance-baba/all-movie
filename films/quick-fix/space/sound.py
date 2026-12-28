"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=round(24.5*sr)
rng=np.random.default_rng(2026)
dry=np.zeros((N,2),np.float32);room=np.zeros_like(dry)
pi=np.pi
def clock(d):return np.arange(round(d*sr))/sr
def noise(d,lo,hi):
 raw=rng.standard_normal(round(d*sr))
 band=sosfilt(butter(3,[lo,hi],btype='bandpass',fs=sr,output='sos'),raw)
 return band/np.sqrt(np.mean(band**2)+1e-9)
def place(t,x,vol,pan=0,wet=.26):
 i=round(sr*t);n=min(len(x),N-i)
 if n<=0:return
 sig=x[:n]*vol
 for k,s in enumerate([-1,1]):
  y=sig*np.sqrt(1+pan*s)
  dry[i:i+n,k]+=y
  room[i:i+n,k]+=y*wet
def swell(t,d,lo,hi,v,p=0,a=.21,b=.34):
 x=clock(d);u=x/d
 env=np.minimum(1,np.minimum(u/a,(1-u)/b))
 place(t,noise(d,lo,hi)*np.sin(env*pi/2)**2,v,p)
def key(t,f,d=5,v=.13,p=0):
 x=clock(d)
 y=np.zeros_like(x)
 for i,(rate,gain) in enumerate([(1,1),(2.001,.42),(3.013,.23),(4.036,.096),(5.02,.061),(6.21,.03)]):
  y+=gain*np.sin(2*pi*f*rate*x)*np.exp(-x*(3.1+i*1.1)/d)
 y*=np.minimum(1,x*128)*np.minimum(1,(d-x)*12)
 place(t,y,v,p,.53)
# Scored independently of the picture, with the same cue clock as the WebGL version.
import sys
def note(t,n,v=.117,d=6):
 key(t,440*2**((n-69)/12),d,v,rng.uniform(-.33,.33))

def thump(t,f,v):
 x=clock(.35)
 place(t,np.sin(2*pi*(x*f+2*(1-np.exp(-x*84))))*np.exp(-x*22),v)
 swell(t,.12,145,1140,v*.38,0,.033,.96)
def rustle(t,d,v):
 for _ in range(int(d*44)):
  swell(t+rng.uniform(0,d),rng.uniform(.024,.129),rng.uniform(1100,2700),rng.uniform(3750,12300),v*rng.uniform(.05,.70),rng.uniform(-.5,.5),.08,.8)
def motor(t,d,f,v):
 x=clock(d)
 env=np.minimum(1,np.minimum(x/.11,(d-x)/.23))
 hz=f*(.5+.5*env+.14*x/d+.007*np.sin(37*x))
 ph=2*pi*np.cumsum(hz)/sr
 sig=.8*noise(d,312,3700)+.52*noise(d,120,540)+np.sin(ph)+.54*np.sin(2*ph)+.21*np.sin(4*ph)
 place(t,sig*env*v*(.91+.09*np.cos(x*54)),1,.12)
def pip(t,f):
 x=clock(.098)
 place(t,np.sin(2*pi*f*x)*np.minimum(1,x*520)*np.minimum(1,(.098-x)*99),.081,.12)
def pluck(t,n,v=.11,d=.35):
 x=clock(d);f=440*2**((n-69)/12)
 angle=2*pi*f*(x+.00044*(1-np.exp(-x*69)))
 y=np.sin(angle)+.67*np.sin(2*angle+.22)+.35*np.sin(3*angle+.36)*np.exp(-20*x)+.19*np.cos(5*angle)*np.exp(-43*x)
 place(t,y*np.exp(-4.91*x/d)*np.minimum(1,x*560),v,-.22)
def gliss(t,d,f,g,v,pan):
 x=clock(d);a=2*pi*np.cumsum(f+(g-f)*np.sin(x/d*1.57)**2)/sr
 place(t,(np.sin(a)+.24*np.sin(a*2.01)+.088*np.sin(a*3))*np.sin(x*pi/d)**.55,v,pan)
from fit import cfg
k=sys.argv[1];meal=k=='meal'
orig=place
def place(t,x,vol,pan=0,wet=.26):orig(t+1.5,x,vol,pan,wet)
for j,n in enumerate([57,64,73]):note(-1.49+j*.26,n,.103,.96)
swell(0,23,134,760,.006,.23,.03,.02)
root=45 if meal else 41
for j in range(36):
 t=.07+.46*j
 if j%2==0:pluck(t,root+[0,7,5,7,0,4,5,7][j//2%8],.133,.63)
 else:
  for n in ([16,19,24] if j%4==1 else [17,21,26]):pluck(t,root+n,.051,.28)
  swell(t,.14,3600,10800,.009,.42,.04,.91)
for a in [.48,3.27,6.24,8.44,14.36,20.92]:
 for j,n in enumerate(([24,28,31,33] if meal else [36,31,28,24])):note(a+j*.22,n+root,.078,.66)
for a,b,r,_ in cfg[k]['plans']:
 swell(8+a,b-a,320,1250,.027,.13,.48,.32)
 thump(8+b,124,.25)
 if r:
  gliss(8+b,.24,309,148,.094,-.3)
  swell(8+b+.6,.82,240,1210,.021,-.12)
 else:note(8+b,81,.081,.49)
if meal:
 swell(0,2.81,560,6000,.014)
 rustle(.14,2.48,.018)
 for j in range(5):
  thump(3.06+.37*j,225,.16);pluck(3.06+.37*j,62+j*2,.08,.26)
 swell(5.8,.54,80,1020,.046);thump(6,98,.18)
 for i in range(4):note(17.49+.21*i,74+i*2,.113,.43)
 note(18.55,83,.135,1.2);note(19.11,79,.117,1.49)
 for i in range(6):
  key(19.3+i*.56,1400+i*131,.24,.04);thump(19.34+i*.56,301,.062)
else:
 pip(.05,903);pip(.24,752);thump(3.03,110,.149)
 for j in range(4):note(18.67+j*.18,69+j*3,.113,.38)
 note(20.16,78,.119,.77);note(20.33,85,.104,.83)
for j,n in enumerate([0,12,16,19,24]):pluck(22.31+.07*j,root+n,.115,.49)
for ch in range(2):
 x=clock(3.82)
 ir=noise(3.82,135,3820)*np.exp(-x*4.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
dry+=room
mix=np.tanh(1.93*dry)*.925
mix[-sr//8:]*=np.linspace(1,0,sr//8)[:,None]
wavfile.write(k+'.wav',sr,(mix*32767).astype('int16'))
