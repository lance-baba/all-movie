"""48 kHz stereo sound desk. Timings in seconds on the 24 fps master."""
import numpy as np, os, json
from scipy import signal as sg
from scipy.io import wavfile
from pathlib import Path
d=Path(os.environ['D'])
sr=48000
N=45*sr
out=np.zeros((N,2))
rng=np.random.default_rng(6672)
def secs(n):return np.arange(round(n*sr))/sr
def smooth(x):
 u=np.clip(x,0,1);return u*u*(3-2*u)
def sin(x):return np.sin(2*np.pi*x)
def band(x,lo,hi):return sg.sosfilt(sg.butter(3,[lo,hi],fs=sr,btype='bandpass',output='sos'),x)
def norm(x):return x/(np.sqrt(np.mean(x*x))+1e-10)
def air(t,lo,hi):return norm(band(rng.normal(size=len(t)),lo,hi))
def place(t0,x,gain=1,pan=0):
 start=round(t0*sr);size=min(len(x),N-start)
 if size<1:return
 out[start:start+size,0]+=x[:size]*gain*np.sqrt(1-pan)
 out[start:start+size,1]+=x[:size]*gain*np.sqrt(1+pan)
def room(t0,x,gain,pan=0,wet=.27):
 place(t0,x,gain,pan)
 body=band(x,150,3800)
 for dt,v,b in [(.036,.55,.51),(.079,.45,-.54),(.161,.34,.7),(.202,.21,-.42),(.367,.14,.4)]:
  place(t0+dt,body,gain*v*wet,b)
 for s in [-1,1]:
  t=secs(1.34);ir=air(t,270,3700)*np.exp(-t*5)*smooth(t/.029)
  place(t0+.053,sg.fftconvolve(body,ir/np.linalg.norm(ir)),gain*wet*.49,s*.89)
def dust(t0,gain,pan=0):
 for _ in range(16):
  t=secs(.17)
  f=rng.uniform(370,3400)
  p=(air(t,640,8500)*.44+sin(f*t))*np.exp(-t*rng.uniform(41,124))
  u=rng.uniform(0,1)
  place(t0+.54*u,p,gain*(1-u),pan+rng.uniform(-.28,.28))
def knock(t0,gain,pan=0):
 t=secs(1.45)
 hit=air(t,410,5000)*np.exp(-t*192)*.45+air(t,88,481)*np.exp(-t*33)*.39
 for freq,level,decay in [(78,.44,9),(151,.74,15),(217,.44,24),(463,.34,9),(701,.14,13),(1188,.22,9),(2274,.074,10),(3426,.035,19)]:
  hit+=sin(t*freq*rng.uniform(.991,1.008)+.11*(1-np.exp(-t*110)))*level*np.exp(-decay*t)
 room(t0,hit*smooth(t/.001),gain,pan,.48)
 for dt,v in [(.039,.2),(.087,.094),(.123,.042)]:
  place(t0+dt,(sin(1436*t)+sin(t*2437)*.41)*np.exp(-36*t),v*gain,pan)
 dust(t0+.018,gain*.097,pan)
for ts,level in [([.25,1.125,2.125],.285),([18.25,19.125,20.125],.202),([37.125,39],.356)]:
 for t,v in zip(ts,[.92,1,.79]):knock(t,v*level,.11)
# Low wind, cloth rustle and suspended dust.
t=secs(45)
for s in [-1,1]:
 g=np.interp(t,[0,5,12,15,17,27,31,33,36.9,39.5,41,45],[1,1.5,.91,.67,.49,.94,.57,.3,.19,.54,1.58,.78])
 place(0,g*(air(t,55,295)*.014+air(t,350,1850)*.0027+air(t,1800,7600)*.00165)*(.86+.23*sin(t*.37+s*.3)),1,s*.83)
# Four-stroke diesel, cyclical compression and coast-down.
t=secs(16.5)
rpm=np.interp(t,[0,3,4.3,6.65,8.1,9.4,14.32,14.72,15.23,16.1],[19,20,24,19,32,24,24,20,11,0])
phase=np.cumsum((rpm+.11*sin(t*2)+.19*sin(t*.55))/sr)
motor=sum(sin(phase*i+.019*sin(phase*.25))*v for i,v in [(1,.29),(2,.71),(3,.22),(4,.56),(6,.31),(8,.12),(11,.14),(15,.09),(21,.038)])
motor+=air(t,81,491)*(.24+.48*smooth((sin(phase*2)-.73)*5))+air(t,1600,5700)*.053
place(0,motor*np.interp(t,[0,3.4,4,7,8,9.4,12.2,13.1,14.5,15.35,15.66],[.041,.046,.033,.048,.075,.038,.047,.034,.089,.047,0]),1,-.23)
def click(t0,a):
 t=secs(.5)
 room(t0,(sin(103*t)*.8+sin(361*t)*.41+air(t,1200,4900)*.3)*np.exp(-24*t),a,0,.31)
for when in [7.71,9.22,14.61,14.96,15.63,40.21,40.39]:click(when,.113)
# Dialogue and short radio squelch.
lines=json.loads((d/'lines.json').read_text())
for i,(start,end,sid,line) in enumerate(lines):
 rate,x=wavfile.read(d/f'line{i}.wav')
 x=sg.resample_poly(x/32768,2,1)
 radio=sid==46
 x=band(x,330 if radio else 104,3580 if radio else 6900)
 x=norm(np.tanh(norm(x)*.55))
 if radio:
  t=secs(end-start+.19)
  place(start-.075,air(t,1000,4200)*(.005+.052*((t<.063)|(t>t[-1]-.078))),1,-.13)
  t=secs(.09)
  place(end+.046,sin(1198*t)*np.exp(-t*19)*smooth(t/.004),.092,-.15)
 room(start,x,.096 if radio else .116,-.095 if radio else .1,.17 if radio else .43)
# Footsteps on grit approach from off screen. No steps under the reply.
for i,ts in enumerate([8.18,8.53,8.96,11.98,16.26,22.78,25.12,31.83,41.12,41.52,41.84,42.11,42.39,42.65,42.94,43.22,43.57,43.88]):
 t=secs(.43)
 a=.043 if ts<40 else .052+.048*(ts-41)/3
 v=air(t,64,158)*np.exp(-t*15)+air(t,870,4900)*.27*np.exp(-t*22)
 room(ts,v*smooth(t/.009),a,.34*sin(i*.041))
 dust(ts,a*.31)
# Scored tension falls away before the two isolated transients.
def pad(start,dur,notes,gain):
 t=secs(dur)
 e=smooth(t/(dur*.48))*smooth((dur-t)/(dur*.4))
 for i,f in enumerate(notes):
  ph=f*t+.042*sin(t*.38+i*.61)
  wave=sin(ph)+.23*sin(ph*2.003)+.13*sin(3*ph)+.12*air(t,f*.964,f*1.039)
  place(start,e*wave,gain/(1+.38*i),.5*(-1)**i)
pad(0,10,[49,73.42,146.83,155.56],.035)
pad(7.6,8.1,[36.7,55,110,220.31],.034)
pad(20.16,13.6,[49,98,146.83,196.13,293.66],.031)
pad(39.22,5.77,[73.42,110,164.81,220.12,293.66,369.99],.063)
t=secs(45)
out*=smooth(t[:,None]/.059)*smooth((45-t[:,None])/.38)
wavfile.write(d/'sound.wav',sr,np.int16(np.tanh(out*1.44)*30220))
print('Peak',np.max(abs(out)))
