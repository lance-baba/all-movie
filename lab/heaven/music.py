"""The sky has a tide. 24s, original additive / modal synthesis, no samples."""
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
from pathlib import Path
import sys
out=Path(sys.argv[1])
sr=48000
rng=np.random.default_rng(71302)
time=lambda d:np.arange(round(sr*d))/sr
T=time(24)
music=np.zeros((len(T),2))
fx=np.zeros_like(music)
def sine(t):return np.sin(t*2*np.pi)
def smooth(t,a,b):
 u=np.clip((t-a)/(b-a),0,1)
 return u*u*(3-2*u)
def noise(t,a,b):
 x=sosfilt(butter(2,[a,b],fs=sr,btype='bandpass',output='sos'),rng.normal(size=len(t)))
 return x/np.std(x)
def hz(n):return 440*2**((n-69)/12)
def put(at,x,pan=0,dest=music):
 i=round(sr*at);k=min(len(x),len(T)-i)
 if k<=0:return
 start=max(0,-i)
 p=np.clip(pan,-.98,.98)
 dest[i+start:i+k]+=((x[:,None]*np.sqrt(np.array([1-p,1+p]).T)))[start:k]
def pluck(at,n,g,pan,slide=0):
 t=time(3.25)
 ph=hz(n)*np.cumsum(1+.012*np.exp(-99*t)+slide*.122*smooth(t,.12,.31)+.0017*sine(5*t))/sr
 sig=0
 for h in range(1,14):
  sig+=np.sin(.187*np.pi*h)*sine(ph*h*(1+.000074*h*h))*np.exp(-(1.61+h**1.39*.24)*t)/h**.77
 sig+=.09*noise(t,2100,7800)*np.exp(-154*t)
 put(at,g*sig*smooth(t,0,.002)*smooth(t,3.23,2.91),pan)
def flute(at,n,d,g):
 t=time(d+.25)
 phase=hz(n)*np.cumsum(1-.098*np.exp(-54*t)+.005*sine(5.37*t)*smooth(t,.13,.43)-.021*smooth(t,d,d+.19))/sr
 x=sine(phase)+.34*sine(phase*2)+.16*sine(phase*3)+.05*sine(phase*4)
 x+=.12*noise(t,2100,5500)*(.43+np.exp(-11*t))
 put(at,g*x*smooth(t,0,.092)*smooth(t,d+.21,d-.12)*(.97+.041*sine(4.98*t)),.24)
def strings(a,n,d,g,p,brass=False):
 t=time(d+.56);edge=smooth(t,0,min(d*.6,.66))*smooth(t,d+.53,d-.17)
 sig=0
 for i in range(4):
  f=hz(n)*rng.uniform(.995,1.005)
  ph=f*t+.021*sine(t*rng.uniform(4,5.1)+rng.random())+rng.random()
  sig+=sine(ph)+.46*sine(ph*2)+.28*sine(ph*3)+.15*sine(ph*4)+.087*sine(ph*5)
 if brass:sig=np.tanh(sig*.48)*3.1
 put(a,g*edge*(sig+.09*noise(t,610,3860)),p)
def drum(at,g,p=0):
 t=time(2.46);f=53*t-2.68*np.exp(-28*t)
 sig=(sine(f)+.61*sine(1.39*f)+.28*sine(f*2.17)+.12*sine(f*3.33))*np.exp(-3.71*t)
 sig+=noise(t,120,823)*.54*np.exp(-15*t)+noise(t,1700,4800)*.19*np.exp(-86*t)
 put(at,g*sig*smooth(t,0,.0021)*smooth(t,2.45,2.15),p)
def bell(at,n,g,pan):
 t=time(8.4);p=t*hz(n)
 x=sum(sine(p*h)*np.exp(-(.38+h*.118)*t)*s for h,s in [(1,.78),(1.006,.26),(1.505,.47),(2.06,.29),(2.71,.29),(4.17,.18),(6.1,.15),(8.8,.061)])
 put(at,g*(x+.3*noise(t,340,2090)*np.exp(-55*t))*smooth(t,0,.005)*smooth(t,8.36,7.73),pan,fx)
# A question of four pitches in a narrow ravine. Reprise it above the roofs.
for i,(a,n) in enumerate([(0,50),(.44,57),(.7,62),(1.26,65),(2.38,69),(2.58,67),(3.48,62),(4.27,57),(4.84,60),(5.13,62),(5.62,69)]):
 pluck(a,n,.27 if i%3==0 else .192,-.44+.53*(i%2),i==3)
for a,n,d in [(1.31,77,.77),(2.39,81,.33),(2.79,79,.59),(3.58,74,1.05),(4.98,72,.36),(5.43,74,.76)]:
 flute(a,n,d,.044)
strings(-.45,38,6,.024,-.23);strings(2.5,45,3.3,.015,.28)
for a in (.02,3.46,5.66,6.06):drum(a,.123)
bell(7.18,38,.213,-.39)
bell(7.22,50,.102,-.21)
# Broad bowed chords open to major sixth. Break the pulse at the dragon pass.
for i,(a,chord) in enumerate([(7.25,[34,41,46,53,62]),(10.12,[36,43,48,55,64]),(12.4,[38,45,50,57,65]),(14.42,[34,41,50,57,62]),(16.52,[31,38,46,53,62]),(18.61,[36,43,48,55,64]),(20.78,[38,45,50,57,66,69])]):
 d=[2.65,2.19,1.99,2.04,2.03,2.12,2.81][i]
 for j,n in enumerate(chord):
  strings(a+j*.036,n,d,(.019 if j<2 else .011)*(1.19 if i>3 else .84),(.27+.102*j)*(-1)**j,i>=4 and j==2)
 if i>=2:
  for k,j in enumerate([1,3,4,2,3,4,3,2]):
   pluck(a+k*d/8,chord[j]+12,.123 if k%2==0 else .076,(-1)**k*.52)
for a,n,d in [(10.33,69,1.96),(12.44,74,1.25),(13.89,77,.49),(14.51,81,1.43),(16.52,79,.88),(17.59,77,.74),(18.58,72,.96),(19.68,76,.81),(20.8,78,2.02)]:
 flute(a,n,d,.054);strings(a,n-12,d,.022,-.14,True)
for a,g in [(7.34,.28),(8.12,.112),(10.31,.21),(12.41,.236),(13.45,.14),(14.47,.26),(15.24,.16),(16.55,.27),(17.04,.11),(17.58,.16),(18.64,.28),(19.42,.17),(19.95,.124),(20.23,.149),(20.79,.31)]:drum(a,g,rng.uniform(-.24,.24))
for i,n in enumerate([50,57,62,66,69,74,81,86]):pluck(20.58+.068*i,n,.172,i*.2-.73)
bell(20.82,50,.092,.54)
for a in [7.24,14.44,20.76]:
 t=time(3.7)
 put(a-1.31,.029*noise(t,3800,11800)*smooth(t,0,1.31)**3*np.exp(-1.93*np.abs(t-1.31)),.48)
# Soundstage. Per-source panning, water in the canyon, silk and moving wing noise.
for j in (-1,1):
 hiss=noise(T,2200,9700)*.0036+noise(T,420,2260)*.014
 falls=np.exp(-((T-1.27*j-2.68)/1.8)**2)+.43*np.exp(-((T-16.7-j*.41)/1.4)**2)
 rise=smooth(T,15.4,20.8)*smooth(T,23.7,21.3)
 put(0,hiss*falls+noise(T,48,258)*(.006+.012*rise+.009*falls)*(.82+.19*sine(.27*T+j)),j,fx)
def passby(a,d,v,p,bright=1):
 t=time(d*2);u=(t-d)/d
 env=(1-u*u)**3*np.exp(-3.71*abs(u))
 x=noise(t,65,418)+.39*bright*noise(t,650,2440)+.12*noise(t,3150,7300)
 put(a-d,v*env*x,p*np.tanh(u*4),fx)
for a,d,g,p in [(1.33,.9,.054,1),(3.47,.53,.046,-1),(4.75,.78,.06,1),(7.51,1.38,.093,-1),(10.75,1.92,.093,-1),(12.54,.69,.057,1),(14.87,1.05,.052,-1),(17.72,1.6,.062,1),(20.43,1.45,.059,-1),(22.3,.69,.04,1)]:
 passby(a,d,g,p)
for i in range(6):
 a=1.55+3.98*i;p=(-1)**i
 for j in range(4):
  passby(a+.32*j-.22,.24,.021,p,2.4)
 t=time(.78)
 ph=np.cumsum((723+113*sine(.73*t)+110*i/6-271*t*t+15*sine(22*t)))/sr
 put(a-.31,(sine(ph)+.44*sine(ph*2)+.14*noise(t,1600,5100))*.017*smooth(t,0,.13)*smooth(t,.76,.21),p*np.tanh(6*(t-.3)),fx)
# The dragon's deep throat and the turbulent wake travel right to left.
t=time(5.23);pan=-.93*np.tanh((t-2.17)*1.74)
f=57+28*smooth(t,.7,1.97)-41*smooth(t,1.96,3.36)+2.43*sine(5*t)+1.38*sine(17*t)
ph=np.cumsum(f)/sr
x=sum(sine(ph*k)*(.89/k**.77)*(.49+.64*np.exp(-((k-6)/2.5)**2)) for k in range(1,26))
x+=noise(t,49,206)*.29+noise(t,337,972)*.19+.31*sine(ph*.49)
# The cry splits into a second pitch, then falls into a noisy, fluttering exhale.
b=np.cumsum(155+242*smooth(t,.5,1.39)-233*smooth(t,1.53,2.96)+16*sine(6*t)+7*sine(14*t))/sr
breath=noise(t,412,1119)*.25+noise(t,1189,2840)*.17
x=x*.69+(.64*sine(b)+.31*sine(2.04*b)+.37*sine(.49*b)+breath)*smooth(t,.57,1.17)*smooth(t,3.52,1.54)*(.72+.27*sine(16.3*t))
put(7.34,np.tanh(x*1.54)*.117*smooth(t,.1,1.86)**2*smooth(t,5.14,2.01)**2,pan,fx)
# Early reflections are close around the gorge. A longer diffuse tail opens above the bridge.
def spatial(bus,decay,level):
 wet=np.zeros_like(bus)
 for i in (0,1):
  t=time(4.5);ir=noise(t,77,5540)*np.exp(-t/decay)*smooth(t,.041,.119)
  ir/=np.linalg.norm(ir)
  for d,v in [(.059,.29),(.127,.21),(.255,.16)]:
   ir[int(sr*(d+i*.011))]+=v
  wet[:,i]=fftconvolve(bus[:,i]*.75+bus[:,1-i]*.25,ir)[:len(bus)]
 return bus+wet*level
music=spatial(music,.59,.21)*(.75+.16*smooth(T,9,15))[:,None]
fx=spatial(fx,.91,.167)*1.05
dip=1-.89*smooth(T,6.02,6.61)*smooth(T,7.31,6.87)
mix=(music+fx)*dip[:,None]
mix=np.tanh(mix*1.81)*.735*(smooth(T,0,.022)*smooth(T,24,23.1))[:,None]
envelope=(dip*smooth(T,0,.022)*smooth(T,24,23.1))[:,None]
for name,a in [('sky',mix),('music',music*envelope),('foley',fx*envelope)]:
 wavfile.write(out/(name+'.wav'),sr,np.int16((a if name=="sky" else a*min(1,.93/np.max(abs(a))))*32767))
