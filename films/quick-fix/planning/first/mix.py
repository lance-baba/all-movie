"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=round(28.5*sr)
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
from scipy.signal import resample_poly
lines=json.load(open('lines.json'))
for j,n in enumerate([55,62,71]):note(.03+j*.21,n,.086,1.12)
swell(0,28.5,100,880,.005)
for t in [1.54,7.88,16.95,26.48]:
 for x in range(3):gliss(t+x*.16,.115,2470,3100,.006,-.43)
for t,root in [(1.5,43),(3.82,40),(5.14,45),(6.35,38),(7.73,43),(9.72,39),(13.88,47),(15.26,43),(16.15,35),(17.21,43),(19.2,40),(20.7,45),(23.32,48),(24.62,38),(26.05,43)]:
 for j,n in enumerate([root,root+19,root+24,root+19]):pluck(t+j*.28,n,.044 if j else .075,.56)
for a,d in [(2.42,.875),(3.71,.67),(4.88,.46),(12.46,.46),(13.8,.67),(14.66,.875),(21.83,.875),(23.12,.67)]:
 t=a+1.5
 swell(t-.06,d,110,675,.043,-.06)
 rustle(t,d*.68,.012)
 thump(t+d,71,.20)
 thump(t+d+.08,121,.07)
swell(7.69,.42,90,590,.032)
thump(7.81,64,.16)
pluck(12.42,36,.1,.9)
gliss(12.86,.4,285,128,.04,.1)
for t in [13.45,14.61,22.12]:
 rustle(t,.29,.023)
 thump(t+.233,209,.093)
for j,n in enumerate([55,62,67,71,74]):note(27.34+j*.082,n,.063,.79)
for ch in range(2):
 x=clock(1.3)
 ir=noise(1.3,135,3820)*np.exp(-x*6.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
bg=dry+room
duck=np.ones(N)
speech=np.zeros_like(dry)
for i,(a,b,s,txt) in enumerate(lines):
 rate,data=wavfile.read('line%02d.wav'%i)
 x=data.astype(float)/32768
 ii=np.where(abs(x)>.009)[0]
 x=x[max(0,ii[0]-450):ii[-1]+575]
 x=resample_poly(x,3,1)
 if len(x)>(b-a)*sr:
  raw=subprocess.check_output(["ffmpeg","-v","error","-f","f32le","-ar","48000","-ac","1","-i","-","-af",f"atempo={len(x)/((b-a-.035)*sr)}","-f","f32le","-"],input=x.astype("f").tobytes())
  x=np.frombuffer(raw,"f")
 x=sosfilt(butter(2,88,fs=sr,btype='high',output='sos'),x)
 x*=min(2.6,.147/np.sqrt(np.mean(x*x)))
 x=np.tanh(x*1.17)
 k=int((a+1.52)*sr);l=k+len(x)
 print(i,round(len(x)/sr,2),round(b-a,2))
 assert l<(lines[i+1][0]+1.49)*sr if i+1<len(lines) else l<N
 speech[k:l]=x[:,None]*([1,.93] if s==95 else [.92,1])
 duck[k:l]=.43
from scipy.ndimage import uniform_filter1d
duck=uniform_filter1d(duck,14000)
out=np.tanh(speech+bg*duck[:,None]*1.48)*.94
out[-6000:]*=np.linspace(1,0,6000)[:,None]
wavfile.write('mix.wav',sr,(out*32767).astype('int16'))
