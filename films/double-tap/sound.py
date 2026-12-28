from pathlib import Path
import os,numpy as np
from scipy.io import wavfile
from scipy.signal import sosfilt,butter
b=Path(os.environ['B'])
r=24000
out=np.zeros(20*r)
def add(s,d,fn):
 pos=round(s*r)
 t=np.arange(min(round(d*r),len(out)-pos))/r
 out[pos:pos+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*330,0,1)
for i,f in enumerate((0,16,50,116,132,156,179)):
 sr,x=wavfile.read(f'audio/{i}.wav')
 assert sr==r
 x=x.astype(float);a=f*2000
 out[a:a+len(x)]=x*min(.83/abs(x).max(),.125/np.std(x))
np.clip(np.mean(out.reshape(240,-1)**2,axis=1)**.5/.115,0,1).astype('<f4').tofile(b/'mouth')
rng=np.random.default_rng(7888)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def note(s,f,d,v,decay):
 add(s,d,lambda t:v*np.exp(-decay*t)*(np.sin(6.283*f*t)+.24*np.sin(6.283*f*2.007*t)))
def clink(s):
 for f in (1330,2150,3640):note(s,f,.31,.038,18)
add(0,20,lambda t:.006*noise(t,74,870))
clink(1.37);clink(3.73)
for k in [84,90,200,206]:
 s=k/12; first=k<100
 add(s,.135,lambda t:np.exp(-t*55)*(.24*noise(t,600,5500) if first else .32*noise(t,120,1750)))
 note(s,880 if first else 196,.134,.14,38)
 note(s+.023,1430 if first else 352,.105,.082,36)
# Paired locator chime, a shorter repeat after the spoken question.
for start,gain in [(7.78,1.),(8.7,.84),(11.87,.32)]:
 for i,f in enumerate([739.99,987.77,1479.98,1174.66]):
  note(start+.132*i,f,.407,.127*gain,7)
add(8.17,.88,lambda t:.088*np.sin(t*np.pi/.88)*noise(t,260,1800))
note(12.75,449,.14,.103,28)
for i,f in enumerate((740,988,1480)):note(17.33+.071*i,f,.34,.092,9)
add(18,2,lambda t:.067*noise(t,1150,7780)+.068*noise(t,130,970))
for i in range(55):
 s=rng.uniform(18,19.93);f=rng.uniform(450,1680)
 add(s,.062,lambda t:.054*np.exp(-44*t)*np.sin(6.283*f*(t+2.4*t*t)))
for i in [18.04,18.49,18.93,19.37,19.76]:
 clink(i)
 add(i,.29,lambda t:.095*np.sin(t*3.14159/.29)*noise(t,510,2500))
wavfile.write(b/'mix.wav',r,(out*.92/max(1,abs(out).max())).astype('float32'))
