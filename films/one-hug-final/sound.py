import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(26*r)
for i,s in [(0,.06),(5,1.54),(4,7.21),(2,16.19),(3,17.94)]:
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.81/abs(x).max(),.119/np.std(x))
np.clip(np.mean(out.reshape(624,-1)**2,axis=1)**.5/.116,0,1).astype('<f4').tofile(b/'speech')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 if s<6:s+=1
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*140,0,1)
add(-1,26,lambda t:.006*noise(t,180,860))
add(-.72,.86,lambda t:.043*noise(t,230,1550)*np.sin(t*np.pi/.86)**2)
for start in [1.56,2.19,3.45,8.47,9.34,12.32,14.66]:
 add(start,.16,lambda t:.19*noise(t,130,1310)*np.exp(-t*26))
for start,duration in [(2.31,.56),(4.19,.77),(11.16,.82),(24.18,1.25)]:
 add(start,duration,lambda t:.119*noise(t,1420,7100)*(.47+.4*np.sin(2*np.pi*(43*t+26*t**2)))*np.sin(np.pi*t/duration)**.41)
 add(start+duration,.1,lambda t:.25*noise(t,550,5800)*np.exp(-45*t))
for start,duration in [(9.38,1.39),(12.35,1.77)]:
 add(start,duration,lambda t:.102*noise(t,430,4300)*np.sin(np.pi*t/duration)*(.67+.26*np.cos(51*t)))
def mew(t):
 f=np.interp(t,[0,.11,.23,.42,.72],[424,701,790,718,390])+8*np.sin(t*55)
 p=np.cumsum(2*np.pi*f/r)
 return np.interp(t,[0,.1,.22,.38,.74],[0,.018,.094,.065,0])*(np.sin(p)+.51*np.sin(2*p)+.28*np.sin(3*p))
add(15.51,.74,mew)
# A shorter, upward mrrp in the pause after the warning, before his answer.
def request_hug(t):
 from scipy.interpolate import PchipInterpolator
 u=t/.48
 pitch=PchipInterpolator([0,.11,.28,.53,.73,.9,1],[312,368,538,683,659,736,711])(u)
 jitter=np.random.default_rng(512).normal(size=len(t))
 pitch+=7*np.sin(58*t)+13*np.sin(154*t)*np.exp(-9*t)+jitter*11
 phase=np.cumsum(2*np.pi*pitch/r)
 ring=np.exp(-((u-.52)/.28)**2)
 env=PchipInterpolator([0,.09,.23,.48,.71,.9,1],[0,.035,.065,.108,.086,.036,0])(u)
 trem=1+.26*np.sin(151*t)*np.exp(-7*t)+.04*np.sin(76*t)
 y=np.sin(phase)+(.35+.43*ring)*np.sin(2*phase+.4)+.39*np.sin(3*phase)+.19*np.sin(4*phase+.8)+.085*np.sin(5*phase)
 y+=.046*sosfilt(butter(2,[880,4500],fs=r,btype="bandpass",output="sos"),jitter)
 return env*trem*y
add(17.41,.48,request_hug)
# Fur brushing the jacket, a soft purr, then a brief quiet double-take.
add(19.33,.85,lambda t:.083*noise(t,130,1450)*np.sin(np.pi*t/.85)**2)
add(20.02,1.29,lambda t:.026*(np.sin(2*np.pi*101*t)+.32*noise(t,95,440))*(.56+.42*np.sin(t*158))*np.sin(t*np.pi/1.29))
add(20.77,.55,lambda t:.081*noise(t,280,2300)*np.sin(np.pi*t/.55)**2)
for start,f in [(14.27,784),(14.41,988),(21.37,490),(25.53,658)]:
 add(start,.43,lambda t:.072*np.sin(6.283*f*t)*np.exp(-9*t))
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
