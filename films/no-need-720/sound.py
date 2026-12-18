import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(20*r)
for i,s in enumerate([0,2.01,3.99,10.06,11.79,12.82,14.13,15.7,17.13]):
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.81/abs(x).max(),.119/np.std(x))
np.clip(np.mean(out.reshape(480,-1)**2,axis=1)**.5/.116,0,1).astype('<f4').tofile(b/'mouth')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*140,0,1)
add(0,20,lambda t:.006*noise(t,85,860))
def knock(s,f,amp):
 add(s,.14,lambda t:amp*(noise(t,540,5200)+.62*np.sin(6.283*f*t))*np.exp(-t*41))
for s in [.025,.55]:
 add(s,.38,lambda t:.115*noise(t,390,1750)*np.sin(t*3.14/.38)**2)
 knock(s+.34,410,.21)
add(2.64,1.14,lambda t:.062*noise(t,130,910)*np.sin(t*2.75)**2)
knock(3.77,176,.4)
add(3.79,.33,lambda t:.11*noise(t,170,1250)*np.sin(t*9.52)**2)
def motor(t):
 rpm=np.clip(np.minimum(t/.063,(.61-t)/.075),0,1)
 ph=np.cumsum((motor_hz+12*np.sin(t*13)-60*t)*rpm)*2*np.pi/r
 return rpm*(.051*np.sin(ph)+.031*np.sin(ph*2)+.036*np.sin(4*ph)+.104*noise(t,420,4500))
for j,motor_hz in [(74,294),(91,312),(106,277)]:
 s=j/12
 knock(s-.027,830,.27)
 add(s,.61,motor)
 knock(s+.59,230,.39)
 knock(s+.63,442,.22)
for s,f in [(9.63,660),(9.74,990),(16.85,788),(16.94,1050)]:
 add(s,.35,lambda t:.062*np.sin(6.283*f*t)*np.exp(-t*11))
# A quiet woodblock ends the repeated line.
knock(19.63,253,.26)
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
