"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=25*sr
rng=np.random.default_rng(710)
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
# room
swell(0,21.5,92,458,.008,.17,.02,.11)
swell(0,21.5,410,3500,.002,-.3,.02,.1)
thump(.04,94,.36);rustle(0,.49,.07)
# lid rebounding
x=clock(.5)
place(.23,np.sin(2*pi*(x*185-7*np.cos(x*22)*np.exp(-x*7)))*np.exp(-x*9),.13)
thump(2.25,133,.21);rustle(2.23,.35,.045)
# mallet notes and upright pizzicato
def pluck(t,n,g=.12,d=.43):
 x=clock(d)
 ph=2*pi*440*2**((n-69)/12)*(x+.00035*(1-np.exp(-x*125)))
 v=np.sin(ph)+.53*np.sin(2.006*ph)+.35*np.sin(ph*3.01)*np.exp(-x*15)+.18*np.sin(ph*5.02)*np.exp(-x*33)
 place(t,v*np.exp(-x*5/d)*np.minimum(1,x*310),g,-.14)
for b in range(37):
 t=.075+b*.45
 if b%2==0:
  pluck(t,[41,48,43,48,41,45,46,48][b//2%8],.132,.62)
 else:
  for n in [[57,60,67],[58,62,64]][(b//4)%2]:pluck(t,n,.052,.24)
  swell(t,.112,4890,12780,.012,.36,.06,.9)
 if b%4==3:swell(t+.295,.071,3900,7990,.011,-.2)
for t,mel in [(.30,[72,76,79,81]),(2.25,[81,79,76,72]),(4.54,[69,72,76,79,81]),(10.81,[74,77,81,84]),(14.14,[72,76,79,84])]:
 for j,n in enumerate(mel):note(t+[0,.28,.45,.90,1.18][j],n,.099,.62)
for n in [53,60,65,69,72]:note(15.68,n,.079,.86)
# bag, pump
rustle(4.34,1.47,.069);swell(4.4,.41,630,2110,.04)
thump(6.23,230,.19);motor(6.27,4.54,354,.039)
rustle(6.51,1.1,.042);rustle(7.76,2.85,.069)
swell(6.28,4.4,1800,6720,.026,-.15,.16,.12)
rustle(10.56,.25,.067)
# releasing the pump
thump(11.29,240,.153);swell(11.29,.30,940,3250,.026,.1,.04,.9)
x=clock(.16)
place(11.28,np.sin(2*pi*(240*x+1440*x*x))*np.exp(-34*x),.126)
# closing and zipper
thump(13.04,81,.32);swell(12.24,.81,190,1250,.052,-.12,.9,.10)
x=clock(.79);u=x/.79
en=np.sin(pi*u)**.55
ph=2*pi*np.cumsum(48+en*182)/sr
place(13.26,en*(noise(.79,1200,8100)*(.023+.155*(.5+.5*np.cos(ph))**5)+.033*np.sin(ph*3)),1)
thump(14.065,281,.23)
for f in [1800,2740,3772]:key(14.08,f,.24,.049,.15)
thump(16.5,72,.31);thump(16.61,117,.12)
swell(16.64,.31,150,970,.032)
pluck(16.78,53,.14);pluck(17.24,60,.16);pluck(17.53,66,.12)
rustle(18.45,.42,.033)
swell(18.8,.65,130,600,.021)
pip(19.995,1950);pip(20.145,1950)
# Terminal chime + fan, then a very low comic answer
for t,n in [(21.5,79),(21.86,74),(22.22,76)]:
 note(t,n,.081,1.92)
swell(21.5,3.5,118,890,.021,-.31,.05,.08)
swell(21.5,3.5,770,3620,.007,.44,.05,.07)
motor(21.52,3.48,169,.015)
for t,n in [(23.71,41),(24.06,36)]:
 pluck(t,n,.205,.87)
 note(t,n+12,.12,.9)
for ch in range(2):
 x=clock(3.82)
 ir=noise(3.82,135,3820)*np.exp(-x*4.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
dry+=room
mix=np.tanh(1.93*dry)*.925
mix[-sr//8:]*=np.linspace(1,0,sr//8)[:,None]
wavfile.write(sys.argv[1],sr,(mix*32767).astype('int16'))
print('peak, rms',abs(mix).max(),np.sqrt((mix**2).mean()))
