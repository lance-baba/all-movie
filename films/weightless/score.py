"""Weightless. Stereo score and foley from waveforms, seed 2711. No samples."""
from pathlib import Path
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
import sys

SR=48000
N=SR*29
rng=np.random.default_rng(2711)
beat=.625
pi=np.pi
music=np.zeros((N,2))
dry=np.zeros_like(music)
def T(d):return np.arange(round(d*SR))/SR
def osc(t):return np.sin(t*2*pi)
def window(t,a,d):
 return np.minimum(1,t/max(.0001,a))*np.minimum(1,np.maximum(0,t[-1]-t)/max(.0001,d))
def filt(x,cut,kind='bandpass'):
 return sosfilt(butter(3,cut,btype=kind,fs=SR,output='sos'),x)
def put(buf,start,v,pan=0):
 n=int(start*SR);end=min(N,n+len(v))
 if n>=end:return
 pan=np.broadcast_to(pan,v.shape)[:end-n]
 a=(pan+1)*pi/4
 buf[n:end,0]+=v[:end-n]*np.cos(a)
 buf[n:end,1]+=v[:end-n]*np.sin(a)
def hiss(t,lo,hi):
 x=filt(rng.standard_normal(len(t)),[lo,hi])
 return x/np.std(x)
def key(m):return 440*2**((m-69)/12)
def felt(start,m,weight=.10,dur=3,p=0):
 t=T(dur)
 f=key(m)
 note=0.
 for k,w in [(1,.88),(2,.37),(3,.17),(4,.05),(5,.08),(7,.023)]:
  x=f*k*(1+.000054*k*k)
  g=(osc(x*t)+.56*osc((x+.58)*t+.06)+.43*osc((x-.47)*t-.007))*.53
  note+=w*g*np.exp(-t*(1.48+.69*(k-1)))
 note+=.034*hiss(t,700,7400)*np.exp(-t*87)
 put(music,start,weight*window(t,.006,.38)*note,p)
def bow(start,m,dur,gain,attack,pan):
 t=T(dur)
 f=key(m)
 v=0
 for rate in [1.,1.0024,.9971,1.004]:
  phase=f*rate*t+.033*osc(4.6*t+rng.random())+.011*osc(t*.72)+rng.random()
  v+=sum(osc(phase*k)/k**1.525 for k in range(1,7))
 env=window(t,attack,1.33)*(.79+.151*osc(.37*t+rng.random()))
 put(music,start,env*v*.34*gain,pan)
def wind(t0,length,pitch,weight):
 t=T(length)
 for pan in [-.84,.81]:
  v=hiss(t,pitch,pitch*5)*(.4+.14*osc(t*.87)+.12*osc(t*1.27+.2))
  v+=hiss(t,1331,6441)*(.063+.03*osc(t*.49+.174))
  put(dry,t0,v*weight*window(t,min(.5,length/3),min(1.15,length/4)),pan)
def rush(at,d,w,reverse=False):
 t=T(2.1*d)
 x=t/d-1.06
 if reverse:x=-x
 env=np.exp(-abs(x)*np.where(x>0,3.41,7.2))*window(t,.15,.36)
 sig=hiss(t,74,288)*.5+hiss(t,270,930)*.35+hiss(t,2040,7820)*.094+osc(115*t-19.3*t*t/d)*.32
 put(dry,at-1.06*d,sig*env*w,.84*np.tanh(x*4))
def impact(at,v):
 t=T(1.31)
 sig=osc(42*t-.963*np.exp(-44*t)+.24*t*t)+.47*osc(84*t-.92*np.exp(-46*t))
 put(music,at,v*sig*window(t,.005,.32)*np.exp(-4.3*t),0)
def bird(at,m,p):
 for dt,k in [(0,1),(.193,.804),(.29,.926)]:
  t=T(.114 if dt else .166)
  h=k*m*(t+.00086*osc(6*t)+.038*t*t)+.14*osc(t*32)
  put(music,at+dt,.029*window(t,.014,.086)*(osc(h)+.13*osc(h*2.001)),p)
def leaves(at,p):
 for _ in range(32):
  t=T(rng.uniform(.012,.085))
  v=hiss(t,2300,9730)*np.exp(-t*47)
  put(dry,at+rng.uniform(0,.27),v*window(t,.002,.021)*rng.uniform(.003,.025),p+rng.uniform(-.16,.16))

wind(0,6,210,.046);wind(4.28,21.72,72,.069);wind(15.9,4.67,313,.057);wind(25.77,3.23,216,.057)
for at in [.09,26.24]:bird(at,2068,-.55)
for at in [.93,27.09]:bird(at,1514,.37)
leaves(.26,-.16);leaves(1.03,.31);leaves(27.34,-.16)
for at,d,w in [(1.65,.63,.193),(5.92,1.17,.36),(10.91,1.24,.20),(15.92,.96,.29),(20.98,1.67,.26),(25.91,.38,.117)]:rush(at,d,w)
impact(1.67,.236);impact(2.01,.106)
for at,m,w in [(1.8,76,.115),(2.68,81,.083),(3.33,83,.12),(4.16,76,.095),(4.78,71,.073),(5.32,73,.118)]:
 felt(at,m,w,3.44,.16)
bow(.64,45,5.42,.103,2.42,0);bow(1.91,64,4.49,.043,.98,-.52)
bow(3.2,59,3.16,.064,1.34,.43)
for i,(bass,chord,melody) in enumerate([
 (38,[50,57,61,64,69],[78,76,73,71,69]),
 (33,[45,52,57,59,64],[76,73,69,71,73]),
 (30,[42,49,57,61,64],[73,76,81,83,85]),
 (45,[50,57,59,62,66],[81,78,76,73,71])]):
 a=6+i*5
 for j,m in enumerate(chord):
  bow(a-.52+rng.uniform(-.114,.12),m,6.57,.083-.006*j,1.27+.114*j,[-.12,.33,-.69,.72,-.43][j])
 bow(a-.2,bass,5.86,.143,.63,0)
 for dt,m in zip([0,1.5,3,4.5,6],melody):
  felt(a+beat*dt,m,.143 if dt in [0,3] else .10,3.1,.154)
 for j in range(16):
  note=chord[[0,2,1,3,2,4,3,2][j%8]]
  if i==3 and j>9:break
  felt(a+beat*j/2+rng.uniform(-.006,.012),note,.048 if j%2 else .073,1.64,(-.64,.54)[j%2])
 for j in ([0,3,4,7] if i<3 else [0]):
  impact(a+j*beat,.167 if not j else .086)
 for j in range(4):
  t=T(1.2)
  if i==3:break
  put(dry,a+(j*2+1)*beat,hiss(t,2100,8700)*window(t,.008,.22)*np.exp(-8*t)*.024,(-1)**j*.42)
felt(26.16,69,.094,2.7);felt(26.39,76,.064,2.51,.24)
# Independent early reflections and diffuse decay. Cut the orchestra at the forest return.
t=T(2.84);clock=np.arange(N)/SR
music*=np.clip((26.12-clock)/.41,0,1)[:,None]+np.clip((clock-26.12)/.02,0,1)[:,None]*(clock>26.12)[:,None]
for i in range(2):
 ir=hiss(t,233,6570)*np.exp(-t*2.98)*window(t,.038,.6)
 ir[:1320]=0
 ir=ir/np.linalg.norm(ir)*.49
 for f,g in [(.024,.17),(.085,-.16),(.167,.119),(.238,.114),(.469,.066)]:ir[round((f+.008*i)*SR)]+=g
 dry[:,i]+=fftconvolve(ir,music[:,1-i])[:N]
combined=music+dry
combined*=window(clock,.057,.886)[:,None]
out=np.tanh(1.18*combined)
out*=.89/np.max(np.abs(out))
wavfile.write(sys.argv[1],SR,(out*32766).astype('int16'))
