"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
cfg=dict(duration=json.load(open("profile.json"))["frames"]/24);sr=48000;N=round(cfg["duration"]*sr)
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
from scipy.signal import resample_poly
import os
from pathlib import Path
family=cfg['duration']==22
def shutter(t):
 for j in [0,.058,.094]:
  swell(t+j,.041,890,8200,.151 if j==0 else .073,-.12,.05,.86)
  thump(t+j,440 if j==0 else 233,.18)
def lick(t,notes,dt=.161,v=.095):
 for j,n in enumerate(notes):pluck(t+j*dt,n,v,.51)
def click(t,p):
 for j in [0,.32]:
  thump(t+j,216+16*(p>0),.26)
  swell(t+j,.073,870,3840,.118,p,.032,.94)
  key(t+j,650 if p>0 else 521,.126,.12,p)
def speech(t,i,v=.169):
 r,x=wavfile.read(f'v{i}.wav')
 x=resample_poly(x.astype(float)/32768,sr//r,1)
 x=sosfilt(butter(2,86,fs=sr,btype='high',output='sos'),x)
 x=np.tanh(x*v/(.001+np.sqrt(np.mean(x*x))))
 place(t,x,1,-.14 if i in [0,2] else 0,.19)
swell(0,N/sr,190,1760,.003)
if family:
 for i,t in enumerate([1.55,3.13,5.46,15.24,11.47]):speech(t,i,.103 if i==4 else .176)
 for t in [100/24,12.5,502/24]:shutter(t)
 for j,n in enumerate([62,66,69,71]):note(.06+j*.20,n,.11,1.51)
 for i,t in enumerate([.05,1.51,5.16,6.44,7.68,8.92,10.27,12.53,13.06,16.91,18.61,19.83]):
  n=[38,45,47,43,42,45,39,38,42,43,45,38][i]
  pluck(t,n,.12,.74)
  if i not in (6,9,10):
   for k in (12,19,24):note(t+.21,n+k,.038,.73)
 pluck(2.84,40,.15,.42);pluck(3.84,38,.134,.41)
 pip(3.96,1030);rustle(5.21,1.01,.028);swell(5.89,.57,276,2220,.025)
 lick(6.68,[62,69,74,78],.135,.067)
 gliss(8.18,.71,288,611,.031,.16)
 pluck(8.91,76,.091,.32);gliss(9.18,.35,552,401,.037,-.15)
 gliss(10.32,.18,401,620,.035,.09);pluck(10.69,73,.124,.29)
 lick(11.14,[66,69,74,76],.11,.077)
 pip(12.33,1240);lick(12.68,[66,69,73,74],.155,.08)
 thump(14.20,112,.107);rustle(14.35,.33,.018)
 rustle(16.97,.64,.033);pluck(17.45,49,.05,.44)
 gliss(18.55,.62,328,649,.039,.35)
 lick(19.17,[69,74,78,81,83],.139,.115)
 for n in [50,57,62,66,74]:note(21.09,n,.075,.9)
else:
 for j,n in enumerate([60,67,70,69,64]):pluck(.08+j*.177,n,.139,.68)
 for j,t in enumerate([.05,1.52,2.88,3.61,4.99,5.74,7.22,8.61,9.44,10.56,11.77,13.19,14.61,15.33,17.71,18.5]):
  n=[36,41,43,36,38,40,41,48,37,38,43,45,43,40,37,48][j]
  pluck(t,n,.18,.74)
  if j not in [8,10,14,15]:
   for k in (16,22,26):pluck(t+.31,n+k,.064,.36)
 for j,(t,d) in enumerate([(1.88,.84),(3.86,.8),(8.8,.55),(10.82,1.05)]):
  rustle(t,d,.056);swell(t,d,340,4100,.064,-.45)
  if j!=2:thump(t+d-.03,168,.109)
 for t in [2.96,4.98,5.91]:
  swell(t,.44,670,2710,.043,.34);gliss(t,.29,314,232,.046,.13)
 motor(6.44,2.65,234,.045);motor(13.40,1.62,255,.047);motor(17.05,.71,265,.034)
 for t in [7.22,7.41,7.59,7.75,8.09,14.22,14.28,14.39]:
  swell(t,.065,870,4440,.06);thump(t,307,.09)
 pluck(9.41,61,.14,.23);gliss(9.59,.37,651,284,.048,-.26)
 for t,p in [(12.61,-.61),(16.45,.65),(19.12,.72)]:click(t,p)
 rustle(13.29,.37,.021);pluck(17.94,43,.12,.55);pluck(18.31,55,.1,.47)
 lick(19.78,[65,64,60,55],.139,.135)
 for n in (36,48,52,55,60):note(20.49,n,.095,.5)
for ch in range(2):
 x=clock(1.0)
 ir=noise(1,120,4280)*np.exp(-x*7.2);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
mix=dry+room
mix=np.tanh(mix*(1.52 if family else 2.19))*.86
mix[-5800:]*=np.linspace(1,0,5800)[:,None]
wavfile.write(Path(os.environ['D'])/'mix.wav',sr,(mix*32767).astype('int16'))
