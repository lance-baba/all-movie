"""Original score in D, 120 bpm. All textures and foley are synthesized."""
import numpy as np, os
from scipy.signal import butter,sosfilt
from scipy.io.wavfile import write
from pathlib import Path
sr=44100
rng=np.random.default_rng(4627)
def time(d):return np.arange(round(d*sr))/sr
T=time(60)
score=np.zeros((len(T),2))
fx=score.copy()
def put(start,wave,pan=0,out=score):
 i=int(sr*start)
 sl=out[i:i+len(wave)]
 sl+=wave[:len(sl),None]*np.sqrt([1-pan,1+pan])
def sin(x):return np.sin(2*np.pi*x)
def noise(t,low,high):
 w=sosfilt(butter(2,[low,high],fs=sr,btype='bandpass',output='sos'),rng.normal(size=len(t)))
 return w/(w.std()+1e-9)
def step(a,b,t=T):
 u=np.clip((t-a)/(b-a),0,1)
 return u*u*(3-2*u)
def hz(n):return 440*2**((n-69)/12)
def pluck(a,n,v=.09,pan=0,d=1.8):
 t=time(d);f=hz(n)
 w=sin(f*t)*np.exp(-t*2.5)+.49*sin(2.002*f*t)*np.exp(-t*4.2)+.26*sin(f*3.006*t)*np.exp(-t*6)+.14*sin(f*5.02*t)*np.exp(-t*10)+.09*sin(.999*f*t)*np.exp(-t*3)
 put(a,v*w*step(0,.005,t)*step(d,d-.11,t),pan)
def pad(a,n,d,v,pan):
 t=time(d);f=hz(n)
 w=0
 for k in [-1,1]:
  p=f*t*(1+k*.002)+.015*sin(t*4.7)+rng.random()
  w=w+sin(p)+.26*sin(2*p)+.13*sin(3*p)
 put(a,w*v*step(0,.55,t)*step(d,d-.8,t),pan)
def bass(a,n,v):
 t=time(1.93)
 p=t*hz(n)
 put(a,(sin(p)+.23*sin(2*p))*.155*v*step(0,.035,t)*step(1.93,1.28,t))
def hit(a,v):
 t=time(.54)
 put(a,v*.24*sin(49*t-2.52*np.exp(-t*41))*np.exp(-t*10)*step(0,.004,t))
def wash(at,volume,side,d=1):
 t=time(2*d)
 u=(t-d)/d
 w=noise(t,105,820)+.35*noise(t,700,3770)
 w=w*volume*np.exp(-abs(u)*5)*step(0,.1,t)*step(d*2,d*1.89,t)
 for k in [-1,1]:put(max(0,at-d),w*np.sqrt(.5+k*side*u*.49),k,fx)
chords=[[47,54,59,62,66,69],[43,50,55,59,62,69],[38,45,54,57,62,66],[45,52,57,61,64,71],[40,47,55,59,62,66]]
prog=[0,1,2,3,0,1,2,3,1,2,0,3,4,1,3,3,0,1,2,3,0,1,2,3,1,3,0,1,2,2]
for j,cid in enumerate(prog):
 a=j*2;c=chords[cid]
 if j in (14,15,29):continue
 bass(a,c[0]-(12 if c[0]>43 else 0),.89)
 for i,n in enumerate(c[1:]):
  pad(a,n,3.35 if j!=28 else 4,.018 if j<16 else .026,(-1)**i*.49)
 for k,idx in enumerate([1,3,2,4,1,3,5,4]):
  if j<2 and k%2 or j>=27 and k%2:continue
  pluck(a+.25*k,c[idx],.083 if k%2==0 else .054,(-1)**k*.36)
 if j<27:
  hit(a,1);hit(a+1,.69)
  if j>2:
   t=time(.19)
   put(a+1,noise(t,820,6000)*np.exp(-t*24)*.048,.18)
   for k in range(4):put(a+.25+.5*k,noise(t,5800,12300)*np.exp(-t*38)*.026,-.28)
for a,melody in [(4,[74,76,78,81,78]),(8,[71,69,66,67,69]),(12,[74,76,78,81,83]),(16,[79,78,74,71,69]),(20,[71,74,76,81,76]),(24,[76,78,79,83,81]),(30,[69,71,74,76,78]),(34,[79,78,74,76,81]),(38,[76,78,81,83,86]),(42,[83,81,78,74,78]),(46,[76,74,71,74,69]),(50,[69,74,76,78,81]),(54,[79,78,76,74,74])]:
 for offset,n in zip([0,.75,1,1.5,2.5],melody):
  pluck(a+offset,n,.127,.13,2.6)
  pad(a+offset,n,1.65,.014,-.2)
for n in [38,50,57,62,66,74]:pluck(56.5,n,.11)
for dt,am in [(.371,.17),(.754,.09),(.043,.11),(.087,.054),(.151,.062)]:
 k=int(dt*sr);score[k:]+=score[:-k,::-1]*am
score*=((1-.84*step(27,29)*step(32.2,29.95))*step(60,57))[:,None]
for side in [-1,1]:
 wind=noise(T,68,380)*.016+noise(T,420,2390)*.005
 put(0,wind*(.8+.18*sin(T*.58+side)+.29*sin(T*.246))*(1-.37*step(38,46)),side,fx)
 put(0,noise(T,62,143)*.033*step(19,3),side,fx)
 water=noise(T,1900,6300)*.008+noise(T,300,1350)*.011
 put(0,water*step(3,6)*step(36,31)*(.78+.28*sin(T*1.15+side)),side,fx)
for a,v,p,d in [(1.2,.105,-1,1.16),(4.55,.145,1,1.42),(11.98,.142,-1,1.56),(14.5,.062,1,1.15),(22.3,.045,-1,1),(29.51,.15,1,1.45),(34.25,.065,-1,1.63),(44.6,.056,1,1.7),(50.84,.064,-1,1.28)]:
 wash(a,v,p,d)
for a in (4.65,12.23,29.52):
 t=time(2.4)
 put(a-.5,(sin(59*t)+.6*sin(92*t)+.3*sin(177*t))*step(0,.44,t)*np.exp(-2.7*abs(t-.55))*.055,0,fx)
for a in [14.46,14.88,15.3,21.18,21.56,27.2,34.04,34.47,50.53,50.95,51.38,55.88,56.26]:
 t=time(.28);put(a,noise(t,230,1330)*.037*step(0,.06,t)*step(.28,.081,t),sin(a*.13)*.7,fx)
for a in [18.3,19.1,23.7,31.1,32.5,36.4,38.6,42.9,48.3,52.7,57.1,58.4]:
 f=rng.uniform(1450,2600)
 for k in range(3):
  t=time(.18);p=f*(1+.076*k)*(t+.068*sin(2.6*t)*t)
  put(a+.234*k,(sin(p)+.22*sin(2*p))*.017*step(0,.04,t)*step(.18,.077,t),sin(.081*a)*.72,fx)
out=np.tanh((score+fx)*1.37)*.94*(step(0,.085)*step(60,58.66))[:,None]
print(out.max(),np.mean(out**2)**.5)
write(Path(os.environ['D'])/'music.wav',sr,(out*32767).astype('int16'))
