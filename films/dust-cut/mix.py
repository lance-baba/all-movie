"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
cfg=dict(duration=13);sr=48000;N=round(cfg["duration"]*sr)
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
swell(0,13,190,1750,.002)
for i,n in enumerate([60,67,70,69,64]):pluck(.08+i*.177,n,.116,.62)
for i,t in enumerate([.1,1.49,2.68,3.33,4.48,5.39,6.24,7.45]):
 n=[36,41,43,36,38,40,41,48][i]
 pluck(t,n,.10,.63)
 for k in (16,22,26):pluck(t+.285,n+k,.036,.28)
for t in [1.81,3.47]:
 rustle(t,.66,.044);swell(t,.64,340,4000,.037,-.43);thump(t+.65,160,.093)
for t in [2.72,4.49,5.19]:swell(t,.37,811,2350,.024,.21)
motor(5.61,1.99,232,.046)
for t in [6.25,6.47,6.65,6.86]:swell(t,.05,860,4170,.059);thump(t,307,.077)
thump(8.36,140,.09)
gliss(8.79,.21,332,547,.043,.26)
rustle(10.20,.34,.035);rustle(11.35,.52,.033);thump(11.55,187,.16)
for j,n in enumerate([55,62,67,71,72]):pluck(12.09+j*.106,n,.118,.44)
swell(12.2,.58,320,1600,.032,-.49)
for i,(t,b,sid,line) in enumerate(json.load(open('lines.json'))):
 r,v=wavfile.read(f'v{i}.wav')
 x=resample_poly(v.astype(float)/32768,3,1)
 audible=np.where(abs(x)>.009)[0]
 x=x[max(0,audible[0]-680):audible[-1]+1100]
 if len(x)>(b-t)*sr:
  x=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-f','f32le','-ar','48000','-ac','1','-i','-','-af','atempo='+str(len(x)/((b-t-.045)*sr)),'-f','f32le','-'],input=x.astype('f').tobytes()),'f')
 place(t,np.tanh(x*.15/(x.std()+.001)),1,.2 if sid==3 else -.2,.13)
for ch in range(2):
 x=clock(1.0)
 ir=noise(1,120,4280)*np.exp(-x*7.2);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],ir/np.linalg.norm(ir))[:N]
mix=np.tanh((dry+room)*1.41)*.77
mix[-5100:]*=np.linspace(1,0,5100)[:,None]
wavfile.write(Path(os.environ['D'])/'mix.wav',sr,(mix*32767).astype('int16'))
