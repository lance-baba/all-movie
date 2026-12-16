"""Original pentatonic motif, additive strings, wind, pitched percussion and foley."""
import numpy as np,os
from pathlib import Path
from scipy.signal import butter,sosfilt
from scipy.io.wavfile import write
sr=36000
rng=np.random.default_rng(1108)
def time(t):return np.arange(round(sr*t))/sr
def sin(x):return np.sin(2*np.pi*x)
def hz(n):return 440*2**((n-69)/12)
def noise(t,f,b):
 n=sosfilt(butter(2,[f,b],fs=sr,btype='bandpass',output='sos'),rng.normal(size=len(t)))
 return n/(n.std()+1e-8)
def s(t,l,r):
 x=np.clip((t-l)/(r-l),0,1)
 return x*x*(3-2*x)
T=time(102)
mix=np.zeros((len(T),2));fx=mix.copy()
def add(at,a,pan=0,dest=mix):
 i=round(sr*at)
 part=dest[i:i+len(a)]
 part+=a[:len(part),None]*np.sqrt([1-pan,1+pan])
def note(at,n,v=.11,pan=0,bend=0):
 t=time(2.7)
 f=hz(n)
 p=f*np.cumsum(1+.005*np.exp(-28*t)+.0016*sin(t*5.17)*s(t,.2,.45)+bend*(s(t,.23,.36)-s(t,.52,.78)))/sr
 out=0
 for k in range(1,10):
  out+=sin(p*k*(1+.000034*k*k))*np.exp(-t*(1.47+.58*k))*np.sin(k*.72)/k**.75
 add(at,v*(out+.046*noise(t,1600,6400)*np.exp(-78*t))*s(t,0,.0017)*s(t,2.7,2.45),pan)
def flute(at,n,d,v):
 t=time(d+.27)
 p=hz(n)*np.cumsum(1-.083*np.exp(-43*t)+.0046*sin(5.18*t)*s(t,.2,.47)+.001*sin(8*t))/sr
 env=s(t,0,.114)*s(t,d+.24,d-.096)
 out=sin(p)+.31*sin(2*p)+.147*sin(3*p)+.079*sin(4*p)+.068*noise(t,900,4750)
 add(at,out*env*v*(1+.069*sin(4.97*t)),.15)
def strings(at,n,d,v,pan):
 t=time(d+.69);p=t*hz(n)
 env=s(t,0,.59)*s(t,d+.69,d-.19)
 a=0
 for k in [-1,1]:
  q=p*(1+k*.0021)+.028*sin(4.76*t+k)+rng.random()
  a+=sin(q)+.29*sin(q*2)+.16*sin(q*3)+.07*sin(q*4)
 add(at,a*v*env,pan)
def boom(at,g=1):
 t=time(1.53)
 out=(sin(47*t-2.47*np.exp(-33*t))+.52*sin(79*t-1.2*np.exp(-27*t))+.28*noise(t,100,700)*np.exp(-13*t))*.28
 add(at,g*out*np.exp(-3.67*t)*s(t,0,.004))
def chime(a,n,v):
 t=time(3.55);p=t*hz(n)
 add(a,v*(sin(p)+.34*sin(p*2.005)+.205*sin(p*2.692)+.149*sin(p*4.217))*np.exp(-1.21*t)*s(t,0,.011),.3)
def wind(a,d,g,pan):
 t=time(d*2);u=(t-d)/d
 x=(noise(t,71,360)+.28*noise(t,930,3700))*np.exp(-abs(u)*5)*g*s(t,0,.05)*s(t,d*2,d*1.89)
 for k in (-1,1):add(a-d,x*np.sqrt(.5+k*u*pan*.49),k,fx)
scale=[50,52,54,57,59,62,64,66,69,71,74,76,78,81,83,86]
seq=[0,4,3,1,4,0,1,3,0,4,1,3,4,0,3,0,4,3,0,1,4,1,3,0,4,1,4,3,1,3,0,4,1,3,4,0,1,3,4,1,3,0,0]
for i,r in enumerate(seq[:8]+[0,3,1,4]+seq[8:24]+[3,1]+seq[24:30]+[4]+seq[30:]):
 a=i*2
 if i in [2,8,29,36]:continue
 energy=.45 if i<6 else .65 if i<16 else 1
 n=scale[r]
 strings(a,n-12,2.11,.042*energy,-.18)
 for j in [0,1,2]:strings(a,scale[r+j*2],2.23,.018*energy,(-1)**j*.45)
 if i<30 or i>=37:
  for k,delta in enumerate([0,2,4,5,7,5,4,2]):
   if i<4 and k%3 or i>46 and k%2: continue
   note(a+.25*k,scale[r+delta],(.082 if k%2 else .123)*energy,.44*sin(i+k*.13))
 if i in [3,6,8,12] or 20<=i<47:
  boom(a,energy)
  if i>=20:boom(a+1.5,.49)
  if 30<=i<36 or 39<=i<46:boom(a+.75,.47);boom(a+1.25,.43)
for a,ns in [(0,[54,57,59,62]),(5,[62,64,66,69]),(16,[74,71,69,66]),(20,[64,66,69,71]),(24,[74,76,78,76]),(28,[71,69,66,64]),(32,[62,66,69,74]),(36,[71,74,76,78]),(40,[81,78,76,74]),(44,[71,69,64,62]),(60,[62,66,69,74]),(64,[76,78,81,78]),(68,[74,76,78,83]),(72,[81,78,76,74]),(76,[71,74,69,66]),(80,[66,69,71,74])]:
 a+=14 if a>=60 else 8 if a>=16 else 0
 for k,(n,l,d) in enumerate(zip(ns,[.02,1,.0+1.51,2.34],[.93,.51,.72,1.46])):
  note(a+l,n,.202,-.21,.065 if k==3 else 0)
  if a>=16:flute(a+l,n,d,.064 if a<60 else .097)
for a in [9.3,18.42,23.42,36.1,39.33,51.7,59.6,67.15,69.7,73.21,84.2,97.87]:
 for k,n in enumerate(scale[3:14]):note(a+.063*k,n,.144,2*k/13-.82)
for a in [13.8,19,24,32.8,40,67.63,74,84,92,98.5]:chime(a,86,.058);chime(a,74,.073)
for n in (38,50,57,62,66,74):note(98.53,n,.145)
for dt,g in [(.042,.15),(.088,.087),(.245,.169),(.384,.124),(.745,.08)]:
 n=round(dt*sr);mix[n:]+=mix[:-n,::-1]*g
for k in [-1,1]:
 add(0,(.021*noise(T,64,286)+.006*noise(T,630,2640))*(.69+.27*sin(.337*T+k)+.19*sin(.12*T))*(1-s(T,92,99)),k,fx)
 add(0,.013*noise(T,1250,5410)*s(T,24,27)*s(T,40,37),k,fx)
 add(0,(.018*noise(T,720,6150)+.043*noise(T,38,120))*s(T,59.71,61.25)*s(T,74,73.66),k,fx)
for a in [4.21,9.33,13.1,16.75,18.92,23.79,32.71,36.25,39.82,47.72,52.4,59.9,65.25,67.53,70.73,74.38,84.34,88.34,92.67,99.43]:
 wind(a,1.47,.095 if a<80 else .043,sin(a))
for a in [61.77,64.78,67.67,70.68,72.57]:
 t=time(2.1)
 add(a,(noise(t,32,108)+.11*noise(t,180,1810)*np.exp(-12*t))*np.exp(-2.12*t)*.222,0,fx)
for a,f in [(50.83,87)]:
 t=time(3.39);p=f*(.97*t+.14*sin(.19*t))
 add(a,(sin(p)+.58*sin(2*p)+.41*sin(3.01*p)+.157*sin(5*p))*s(t,0,.69)*s(t,3.39,1.31)*.113,-.2,fx)
for a in [18.98,19.47,65.22,67.63,68.5,95.74,99.42]:
 t=time(1.16)
 add(a,.048*(noise(t,1530,4500)*np.exp(-14*t)+sin(t*1147)+.47*sin(1958*t))*np.exp(-4.9*t)*s(t,0,.007),-.48,fx)
for i in range(61):
 a=(i+.5)/3.64
 if any(abs(a-x)<w for x,w in [(4.2,.49),(9.3,.67),(13.1,.83)]):continue
 t=time(.21)
 add(a,(noise(t,93,342)+.53*noise(t,1550,5400))*np.exp(-29*t)*s(t,0,.003)*.092,(-1)**i*.17,fx)
for a in [4.58,9.846,13.808,16.73,19,65.22,67.63,95.72]:boom(a,.82)
for a in [10,14,19,56]:
 for j,n in enumerate([62,69,71,74]):note(a+j*.46,n,.163)
mix*= (1-.94*s(T,16.69,17.24)*s(T,19.18,18.88))[:,None]
audio=np.tanh((mix+fx)*1.32)*.94*(s(T,0,.17)*s(T,102,99.91))[:,None]
write(Path(os.environ['D'])/'score.wav',sr,(audio*32767).astype('int16'))
