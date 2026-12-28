import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(20*r)
for i,s in enumerate([.53,2.59,5.73,7.94,9.88,12.72,15.29,17.57]):
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.81/abs(x).max(),.119/np.std(x))
np.clip(np.mean(out.reshape(240,-1)**2,axis=1)**.5/.116,0,1).astype('<f4').tofile(b/'mouth')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*140,0,1)
add(0,20,lambda t:.006*noise(t,85,860))
def knock(s,f,amp):
 add(s,.14,lambda t:amp*(noise(t,540,5200)+.62*np.sin(6.283*f*t))*np.exp(-t*41))
knock(.47,431,.145)
knock(8.02,236,.10)
for s,f in [(.74,1120),(8.31,1120),(12.24,670),(12.35,928)]:
 add(s,.22,lambda t:.053*np.sin(6.283*f*t)*np.exp(-t*17))
for s,f in [(15.16,448),(16.7,302),(16.91,205),(19.53,381),(19.68,259)]:knock(s,f,.141)
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
