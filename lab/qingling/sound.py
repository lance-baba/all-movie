"""Qingling. Procedural stereo rail approach, room perspective, enamel and chime.
No samples, dialogue or music. Relative to the start of film B, 48 kHz.
"""
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile
import os
root=Path(os.environ['D'])
rate=48000
n=18*rate
rng=np.random.default_rng(79047)
t=np.arange(n)/rate
tau=np.pi*2
def rise(x):return np.clip(x,0,1)**2*(3-2*np.clip(x,0,1))
def time(sec):return np.arange(int(sec*rate))/rate
def band(lo,hi,n=n):
 f=signal.sosfilt(signal.butter(3,[lo,hi],fs=rate,btype='bandpass',output='sos'),rng.normal(size=n))
 return f/(np.std(f)+1e-8)
def stereo():return np.zeros((n,2))
def lay(track,x,start=0,pan=0):
 first=round(start*rate)
 for i,p in enumerate([-pan,pan]):
  begin=first+round(max(0,-p)*.00052*rate)
  count=min(len(x),n-begin)
  if count>0:track[begin:begin+count,i]+=np.sqrt(.5+.48*p)*x[:count]
def env(curve):
 a,b=zip(*curve);return np.interp(t,a,b)
def hall(track,sec,decay,pre,level):
 x=time(sec);out=track.copy()
 for i in range(2):
  ir=(.57*band(130,3100,len(x))+.3*band(70,960,len(x)))*np.exp(-decay*x)*rise((x-pre)/.023)
  ir=ir/np.linalg.norm(ir)
  base=.7*track[:,i]+.3*track[:,1-i]
  out[:,i]+=level*signal.fftconvolve(base,ir[:])[:n]
 return out
air,train,town,inside=stereo(),stereo(),stereo(),stereo()
room=rise((t-5.975)/.05)*rise((9.035-t)/.062)
stop=rise((15.805-t)/.063)
# Soft wind and water still dripping off the roof. Slightly different ears.
for p in (-.81,.81):
 sway=.8+.25*np.sin(tau*t*.196+p)+.16*np.sin(tau*t*.31-p*2)
 lay(air,(.013*band(95,430)+.007*band(680,2800)+.0029*band(3300,9100))*sway,pan=p)
for at,pan,strength in [(.029,-.5,.147),(.216,.14,.115),(.502,-.36,.073),(1.272,.3,.109),(2.36,.6,.058),(3.65,-.2,.042),(9.34,-.4,.055),(10.22,-.6,.056),(16.062,.26,.049),(17.57,-.51,.028)]:
 x=time(.25)
 pitch=rng.uniform(870,1550)
 z=(np.sin(tau*pitch*(x-0.0012*(1-np.exp(-x*303))))*np.exp(-72*x)+.49*np.sin(tau*3540*x)*np.exp(-159*x)+.38*band(450,6650,len(x))*np.exp(-60*x))
 lay(air,z*strength*rise(x/.0012),at,pan)
# A small bird in the valley, falling silent as the rails take over.
for at,f in [(.91,2410),(1.064,2680),(1.22,2580),(4.87,3000),(5.08,2550)]:
 x=time(.157)
 lay(air,.013*np.sin(tau*(x*f+230*x*x+19*np.sin(19*x)))*np.sin(np.pi*x/.157)**3,at,.69)
air=hall(air,.8,5,.028,.38)
air*=((1-.75*room)*(.29+.71*rise((15.9-t)/.48)))[:,None]
# Rail joints arrive in pairs. Each impact has two sets of short mechanical modes.
force=env([(0,.19),(.18,.31),(.65,.57),(2,.63),(3.2,.81),(5,.9),(7,1.1),(9,.98),(11,1.2),(13,1.58),(14.6,1.9),(15.78,2.55)])
roll=t*.965+.024*t*t
grow=rise((t-7)/8.7)
rock=1+.215*np.sin(tau*roll)+.14*np.sin(tau*roll*2)
low=(.077*band(32,77)+.057*band(72,176)+.024*band(188,267))*rock
lay(train,low*force,pan=.023)
for a in [-.6,.66]:
 lay(train,(.022*band(254,518)+.009*band(540,2600)+.0043*band(2900,7900))*force*rock*(.5+grow*1.42),pan=a)
phase=tau*(54.4*t+.418*t*t+.028*np.sin(19*t))
lay(train,(.069*np.sin(phase)+.039*np.sin(phase*2)+.015*np.sin(phase*3.016))*force)
for at in [.216,.49,1.28,1.53,2.31,2.53,3.23,3.43,4.13,4.33,5.013,5.216,5.85,6.04,6.656,6.845,7.45,7.63,8.224,8.405,8.96,9.14,9.68,9.85,10.39,10.56,11.08,11.24,11.734,11.896,12.38,12.53,13.01,13.16,13.62,13.77,14.22,14.36,14.79,14.93,15.342,15.479]:
 x=time(.59)
 amp=force[int(at*rate)]*rng.uniform(.74,1.1)
 bell=sum(a*np.sin(tau*x*f)*np.exp(-x*k) for a,f,k in [(.49,82,21),(.34,138,32),(.22,372,39),(.076,722,19),(.035,1435,13),(.024,1678,14)])
 noise=.13*band(560,3110,len(x))*np.exp(-x*41)+.21*band(90,360,len(x))*np.exp(-x*32)
 lay(train,(noise+bell)*amp*rise(x/.0026),at,.13*np.sin(at*13))
# Distant multi-chime air horn. Offset reed startup and independently phased harmonics.
for at,duration,gain,pan in [(2.545,1.884,.070,.31),(5.024,.639,.053,.28),(10.644,2.64,.097,.21),(13.77,1.918,.116,.06)]:
 for i,hz in enumerate([218.2,275.3,326.3,409.9]):
  x=time(duration)
  flutter=1+.046*np.cos(tau*x*(5+i*.43))
  xphase=tau*hz*(x-.0019*(1-np.exp(-21*x))-.00009*np.sin(23*x+i)+.00049*x*x)
  pressure=rise(x/(.155+.022*i))*rise((duration-x)/.27)*flutter
  horn=sum(w*np.sin(j*xphase+1.2*i) for j,w in enumerate([0,1,.53,.28,.142,.076,.03]) if j)
  lay(town,pressure*horn*gain*(1-i*.144),at+i*.0105,pan)
town=hall(town,2.9,2.05,.123,.64)
# A reflection from the gorge and increasing wheel squeal around the curve.
for k in range(3):
 at=11.27+k*.48
 x=time(15.84-at)
 freq=[737,1047,1589][k]
 lay(train,np.sin(tau*freq*(x+.0011*np.sin(3*x)+.004*x*x))*(.029+.012*np.sin(47*x))*rise(x/1.8)*rise((15.84-at-x)/.256),at,(-1)**k*.45)
train=hall(train,.85,6.59,.032,.235)+town
filtered=signal.sosfilt(signal.butter(2,620,fs=rate,output='sos'),train,axis=0)
train=(train*(1-room[:,None])+filtered*room[:,None]*.53)*stop[:,None]
# Local enamel chatter, modulated by the same oscillators as vibration() in motion.inc.
x=time(3)
arg=tau*(x*6.15+.14*x*x)
offset=(.65*np.sin(arg)+.35*np.sin(.561*arg))*rise((x-.14)/.72)*(.62+.38*np.cos(6.2*x)**2)
hits=signal.find_peaks(abs(offset),height=.23,distance=int(.057*rate))[0]
# The desk absorbs the impact. Mix short wood transients with a few
# enamel resonances instead of ringing the same high note on every peak.
scratch=band(320,3400,len(x))
lay(inside,.012*scratch*np.abs(np.gradient(offset)*rate/22)**1.35,6,-.22)
for index in hits:
 x=time(.153)
 impact=abs(offset[index])
 pitch=rng.uniform(.975,1.018)
 note=sum(a*np.sin(tau*f*pitch*x)*np.exp(-fall*x) for a,f,fall in [(.092,274,71),(.068,530,108),(.027,1740,65),(.032,2915,61),(.014,3586,113)])
 note+=(.066*band(840,7700,len(x))+.092*band(300,960,len(x)))*np.exp(-x*140)
 lay(inside,rise(x/.0006)*note*impact**1.45*rng.uniform(1.12,2.12),6+index/rate,-.17)
inside=hall(inside,.391,13,.007,.25)
# The hidden mechanical escapement, followed by one station bell with a long tail.
chime=stereo()
for at in [16.215,17.215]:
 x=time(.119);lay(chime,(.081*band(720,2540,len(x))+.092*np.sin(tau*1307*x))*np.exp(-x*94),at,-.17)
x=time(1.731)
strike=.15*band(570,6300,len(x))*np.exp(-101*x)
for f,g,k in [(283.1,.15,1.34),(552,.31,1.62),(554,.112,2.07),(671,.124,2.9),(825.3,.097,2.1),(1108,.13,2.76),(1433.9,.097,3.56),(1901,.092,5.7),(2315,.062,6.84),(3657,.046,7.3)]:
 strike+=np.sin(tau*f*x)*g*np.exp(-k*x)
lay(chime,strike*rise(x/.0017),16.268,-.13)
chime=hall(chime,1.65,3.62,.047,.44)
mix=air+train*.72+inside+chime
mix=signal.sosfilt(signal.butter(2,31,fs=rate,output='sos',btype='highpass'),mix,axis=0)
mix=np.tanh(mix*1.46)*.83*(rise(t/.014)*rise((18-t)/.214))[:,None]
wavfile.write(root/'track.wav',rate,np.rint(mix*32767).astype(np.int16))
print('stereo',len(t),'peak',np.abs(mix).max(),'cup rattles',len(hits))
