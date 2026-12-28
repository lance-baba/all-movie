"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=round(30.5*sr)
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
for j,n in enumerate([57,64,73]):note(.02+j*.27,n,.084,.99)
for j in range(42):
 t=1.54+.5*j
 if j%2==0:pluck(t,[41,48,46,48,41,45,46,48][j//2%8],.094,.66)
 else:
  for n in ([57,60,65] if j%4==1 else [58,62,67]):pluck(t,n,.042,.28)
  swell(t,.12,4200,9650,.009,.3,.03,.9)
for a in [4.87,7.45,11.48,14.91,19.03,21.28]:
 for j,n in enumerate([77,72,69]):note(a+j*.215,n,.059,.53)
pip(1.51,936);pip(1.64,738)
swell(7.85,2.17,320,1300,.022)
thump(10.1,139,.205);gliss(10.12,.19,252,134,.081,.2)
swell(10.64,.84,210,1210,.022)
for j in range(4):note(15.08+j*.155,69+j*2,.047,.39)
for a in [17.07,18.72]:
 thump(a,310,.17);key(a,1610,.123,.082)
swell(17.3,1.22,390,1780,.019)
note(18.81,78,.104,.69);note(18.97,85,.102,.74)
rustle(21.22,.72,.05)
swell(22.75,7.75,100,590,.022,-.31,.05,.08)
swell(22.75,7.75,770,3620,.004,.44,.05,.09)
motor(28.27,2.23,163,.021)
for j,n in enumerate([41,48,53,60,65]):pluck(29.57+.103*j,n,.142,.56)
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
