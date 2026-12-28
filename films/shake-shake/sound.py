import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
b=Path(os.environ['B'])
r=24000
out=np.zeros(20*r)
for i,s in [(0,.035),(1,2.55),(7,7.67),(3,14.29),(4,16.76)]:
 sr,x=wavfile.read(f'audio/{i}.wav')
 x=resample_poly(x.astype(float),r,sr).reshape(-1)
 a=int(s*r)
 out[a:a+len(x)]=x*min(.86/abs(x).max(),.135/np.std(x))
np.clip(np.mean(out.reshape(240,-1)**2,axis=1)**.5/.12,0,1).astype('<f4').tofile(b/'mouth')
rng=np.random.default_rng(455)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def add(s,d,fn):
 t=np.arange(round(d*r))/r
 out[round(s*r):round(s*r)+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*220,0,1)
add(0,20,lambda t:.005*noise(t,85,860))
def knock(s,f,amp,dec=41):
 add(s,.24,lambda t:amp*(noise(t,540,5200)+.62*np.sin(6.283*f*t)+.21*np.sin(6.283*f*1.534*t))*np.exp(-t*dec))
def pop(s):
 knock(s,810,.16,45);knock(s+.035,445,.13,30)
def chime(t,f,s):
 add(t,.58,lambda u:s*np.exp(-u*9)*(np.sin(6.283*f*u)+.39*np.sin(6.283*f*2.014*u)))
for t in [3.76,3.98,4.17]:knock(t,284,.14)
pop(4.30);knock(5.39,360,.1)
add(5.735,.32,lambda t:.31*(np.sin(6.283*t*(190-245*t))+.82*noise(t,130,2200))*np.exp(-t*21))
chime(5.774,758,.032)
add(6.695,.25,lambda t:.07*np.sin(6.283*t*(512-645*t))*np.exp(-t*10))
for j in range(7):
 s=8.62+j*.23
 knock(s,586+j*17,.107,47)
 add(s-.10,.19,lambda t:noise(t,1370,8240)*.042*np.sin(3.14*t/.19))
 for k in range(10):
  off=rng.random()*.127
  knock(s-.08+off,620+rng.random()*290,.024,83)
pop(10.94);knock(11.45,690,.074)
for i in range(28):add((151.55+i*.316)/12+rng.random()*.012,.034,lambda t:noise(t,980,6600)*.043*np.exp(-t*89))
chime(13.46,988,.047);chime(13.59,1318,.032)
for s in [15.92,16.065,16.82]:knock(s,560,.11,54)
for s,f in [(17.84,294),(18.11,370),(18.48,440),(19.17,220)]:
 add(s,.52,lambda t:.06*np.sin(t*f*6.283+1.9*np.exp(-t*19)*np.sin(t*f*6.283*2))*np.exp(-t*10))
knock(19.47,720,.068)
out[-2400:]*=np.linspace(1,0,2400)
wavfile.write(b/'mix.wav',r,(np.tanh(out)*32767).astype('int16'))
