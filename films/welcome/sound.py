"""Original pizzicato, cafe room tone, folding, flight, stamp, ladder and tool."""
import numpy as np, os
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io.wavfile import write
from pathlib import Path
rate=48000
r=np.random.default_rng(667)
mix=np.zeros((rate*22,2))
def shape(d):
 return np.arange(round(d*rate))/rate
def tone(freq,t):return np.sin(t*freq*2*np.pi)
def air(t,lo,hi):
 x=sosfilt(butter(2,[lo,hi],fs=rate,btype='bandpass',output='sos'),r.normal(size=len(t)))
 return x/np.std(x)
def put(a,x,p=0):
 first=int(a*rate);chunk=mix[first:first+len(x)]
 chunk+=x[:len(chunk),None]*np.sqrt([1-p,1+p])
def hit(a,f,v,d,p=0):
 x=shape(d)
 y=sum(tone(f*k,x)*np.exp(-x*(3+2*k)/d)/k for k in [1,2.03,3.62,5.05])
 put(a,v*(y+.35*air(x,1100,5900)*np.exp(-x*104))*np.minimum(1,x*1100),p)
def brush(a,d,v,lo,hi,p=0):
 t=shape(d);put(a,air(t,lo,hi)*np.sin(t*np.pi/d)**1.8*v,p)
def note(a,n,g,d):
 t=shape(d);f=440*2**((n-69)/12)
 y=sum(tone(f*(j+j*j*.00022),t)*np.exp(-(2.4+j)*t/d)*j**-1.2 for j in range(1,6))
 put(a,y*g*np.minimum(1,t*197),r.uniform(-.34,.34))
x=shape(22)
for p in [-.65,.65]:
 put(0,air(x,105,630)*.005+air(x,800,5100)*.0019,p)
for a in [.14,1.28,6.27,8.23,11.41,20.6]:
 hit(a,1582,.016,.39,.5);hit(a+.11,2293,.019,.54,.65)
for a,n in [(0,43),(.41,55),(.75,62),(1.24,43),(1.5,63),(1.94,61),(2.26,58),(3.68,72),(5.49,79),(6.14,43),(6.63,50),(7.5,46),(8.17,58),(8.59,62),(8.98,67),(10.3,36),(11.4,43),(11.84,55),(12.27,59),(12.7,62),(13.14,67),(16.19,55),(16.65,62),(17.18,66),(19.26,42),(19.49,49),(19.75,58),(20.02,64),(20.29,69),(20.52,70),(21.01,43)]:
 note(a,n,.085 if n<55 else .053,1.24 if a>19 else .86)
for a in [.04,1.15,2.19]:brush(a,.39,.031,500,2840,-.3)
for a in [2.59,2.87,3.12,3.35,6.68,7.28,7.46,7.61]:
 brush(a,.18,.055,1660,11720)
 hit(a+.12,813,.026,.067)
t=shape(1.42);ph=np.sin(2*np.pi*(650*t+120*t*t-77*t**3))
for p in [-.72,.72]:
 gain=np.sin(t*np.pi/1.42)**2*(1+(t-.71)*p)
 put(4.09,gain*(air(t,400,2500)*.043+ph*.032),p)
hit(5.4,352,.19,.42);hit(5.43,998,.055,.46)
for a in [5.9,6.09,15.94,16.21,16.66,20.9]:
 hit(a,162,.11,.41,-.45);hit(a+.029,363,.048,.39,-.26)
brush(9.99,.23,.046,230,1300)
hit(10.23,97,.35,.43);hit(10.25,317,.12,.28);brush(10.46,.095,.046,1302,4910)
hit(12.22,1325,.074,.51)
for a in [13.77,14.14,14.49,14.84,15.19]:
 t=shape(.21);put(a,(tone(587+22*t,t)*.026+.042*air(t,900,5800))*np.sin(t*15)**2)
 hit(a+.2,488,.044,.112)
hit(18.82,1280,.075,.88,.53);hit(18.82,1920,.04,.68,.63)
for j in range(2):
 x=shape(.52)
 room=r.normal(size=len(x))*np.exp(-12*x)*(x>.027)
 mix[:,j]+=fftconvolve(mix[:,j],room)[:len(mix)]*.16/np.linalg.norm(room)
mix*=np.interp(np.arange(len(mix))/rate,[0,.02,21.5,22],[0,1,1,0])[:,None]
write(Path(os.environ['D'])/'mix.wav',rate,(30200*np.tanh(2.1*mix)).astype('int16'))
