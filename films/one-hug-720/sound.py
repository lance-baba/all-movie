import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(24*r)
for i,s in enumerate([1.23,5.51,16.69,19.12,6.99]):
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.81/abs(x).max(),.119/np.std(x))
np.clip(np.mean(out.reshape(576,-1)**2,axis=1)**.5/.116,0,1).astype('<f4').tofile(b/'speech')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*140,0,1)
add(0,24,lambda t:.006*noise(t,180,860))
for start in [1.56,2.19,3.45,8.47,9.34,12.32,14.66]:
 add(start,.16,lambda t:.19*noise(t,130,1310)*np.exp(-t*26))
for start,duration in [(2.31,.56),(4.19,.77),(11.16,.82),(22.18,1.21)]:
 add(start,duration,lambda t:.119*noise(t,1420,7100)*(.47+.4*np.sin(2*np.pi*(43*t+26*t**2)))*np.sin(np.pi*t/duration)**.41)
 add(start+duration,.1,lambda t:.25*noise(t,550,5800)*np.exp(-45*t))
for start,duration in [(9.38,1.39),(12.35,1.77)]:
 add(start,duration,lambda t:.102*noise(t,430,4300)*np.sin(np.pi*t/duration)*(.67+.26*np.cos(51*t)))
def mew(t):
 f=np.interp(t,[0,.11,.23,.42,.72],[424,701,790,718,390])+8*np.sin(t*55)
 p=np.cumsum(2*np.pi*f/r)
 return np.interp(t,[0,.1,.22,.38,.74],[0,.018,.094,.065,0])*(np.sin(p)+.51*np.sin(2*p)+.28*np.sin(3*p))
add(15.51,.74,mew)
add(18.16,.74,lambda t:.77*mew(t*.95))
for start,f in [(5.12,659),(5.23,880),(14.27,784),(14.41,988),(21.78,490),(23.56,658)]:
 add(start,.43,lambda t:.072*np.sin(6.283*f*t)*np.exp(-9*t))
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
