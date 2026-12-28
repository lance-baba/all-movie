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
clink(2.946);clink(3.58)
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
# Four small, separated phrases. Keep the search chime and first tap free.
def pluck(s,midi,level=.039,decay=7):
 f=440*2**((midi-69)/12)
 def string(t):
  x=2*np.pi*f*(t+.00012*(1-np.exp(-100*t)))
  return level*np.minimum(1,200*t)*np.exp(-decay*t)*(np.sin(x)+.42*np.sin(2.002*x)*np.exp(-5*t)+.22*np.sin(3.001*x)*np.exp(-12*t)+.1*np.sin(4.01*x)*np.exp(-19*t))
 add(s,.76,string)
def sweep(s,d,v,lo,hi):
 add(s,d,lambda t:v*noise(t,lo,hi)*np.sin(np.pi*t/d)**2)
for s,d,v,a,c in [(.03,.51,.058,720,5400),(.57,.48,.041,320,2600),(1.94,.48,.021,330,2400),(3.03,.45,.029,180,1550),(5.61,.5,.026,260,2240),(6.42,.32,.03,1300,5600),(7.63,.49,.037,140,930),(9.61,.46,.031,210,2700),(13.19,.73,.034,140,1460),(15.28,.68,.032,780,3800),(16.26,.35,.043,120,1610),(16.96,.24,.034,250,2310),(17.61,.57,.045,110,1410)]:sweep(s,d,v,a,c)
for s,k in [(0.06,43),(.37,55),(.68,59),(1.0,62),(1.33,48),(2.0,55),(2.32,60),(2.65,64),(3.31,57),(3.63,60),(3.96,64),(4.29,43),(4.96,50),(5.29,55),(5.94,59),(6.27,66),(9.78,52),(10.1,55),(10.51,59),(11.11,48),(11.47,55),(12.73,59),(13.07,43),(13.71,50),(14.04,55),(14.38,57),(14.71,59),(15.16,62),(15.45,67)]:
 pluck(s,k,.034 if k>=55 else .048)
for s,k in [(18.016,36),(18.055,48),(18.12,52),(18.26,55),(18.51,60),(18.72,64),(18.98,60),(19.23,55),(19.47,48),(19.52,60),(19.57,67)]:pluck(s,k,.061,6.7)
# Low paired haptic sound just before the book starts to move.
for s in [7.79,8.11]:
 add(s,.24,lambda t:.053*np.sin(np.pi*t/.24)*np.sin(2*np.pi*117*t)*(1+.41*np.sin(2*np.pi*232*t)))

wavfile.write(b/'mix.wav',r,(out*.92/max(1,abs(out).max())).astype('float32'))
