import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(22*r)
for i,s in enumerate([.08,3.91,8.46,16.55,16.66,18.54]):
 if i==3:continue
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.81/abs(x).max(),.119/np.std(x))
np.clip(np.mean(out.reshape(528,-1)**2,axis=1)**.5/.116,0,1).astype('<f4').tofile(b/'mouth')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*140,0,1)
add(0,22,lambda t:.013*noise(t,120,760))
for s,d,n in [(.36,1.51,1),(6.08,1.75,8),(14.78,1.75,3),(20.21,.29,1)]:
 if s==6.08:
  q=np.arange(round(d*r))/r
  v=np.clip(q/1.06,0,1)
  out[round(s*r):round(s*r)+len(q)]+=.106*noise(q,510,4300)*np.abs(np.cos(np.pi*(8*v-2.5*v*v)))**1.5*(1-v**3)
  continue
 add(s,d,lambda t:.104*noise(t,510,4300)*np.abs(np.sin(t*np.pi*n/d))**1.5)
def motor(t):
 rpm=np.clip(np.minimum(t/.16,(4.43-t)/.21),0,1)
 p=np.cumsum((178+7*np.sin(4.34*t))*rpm)*2*np.pi/r
 return rpm*(.039*np.sin(p)+.019*np.sin(3*p)+.014*np.sin(6*p)+.043*noise(t,740,3600))*(.85+.15*np.cos(p/8))
add(10.04,4.43,motor)
add(20.51,1.49,motor)
for a in [10,14.3,20.48]:
 add(a,.074,lambda t:.42*noise(t,860,6300)*np.exp(-t*63))
for s in rng.uniform(10.3,14.37,85):
 add(s,.05,lambda t:.044*np.sin(t*(rng.uniform(3200,7500)+t*46000))*np.exp(-85*t))
for s,f in [(2.13,659),(2.32,988),(3.02,330),(7.95,196),(9.35,494),(16.49,659),(16.61,831),(20.21,988)]:
 add(s,.67,lambda t:.085*np.sin(6.283*f*t)*np.exp(-7*t))
for s in [7.37,7.58]:
 add(s,.145,lambda t:.053*noise(t,320,1800)*np.sin(np.pi*t/.145)**2)
add(7.84,.45,lambda t:.06*noise(t,390,1320)*np.sin(np.pi*t/.45)**2)
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
