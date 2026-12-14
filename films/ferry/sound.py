"""Single 48 kHz clock. All sound is synthesis, including the harbor and rain."""
from pathlib import Path
import json,sys
import numpy as np
from scipy.signal import butter, sosfilt,fftconvolve
from scipy.io.wavfile import write
from cues import rows
schedule=json.loads(Path(__file__).with_name('timeline.json').read_text())
assert schedule['frames']==1440 and schedule['fps']==24
assert [(s['set'],s['last']+1,s['peak']) for s in schedule['shots']]==[r[:3] for r in rows]
rate=48000
rng=np.random.default_rng(170706)
n=rate*60
mix=np.zeros((n,2),np.float64)
def smooth(x):
 x=x.clip(0,1)
 return x*x*(3-2*x)
def sin(x):return np.sin(2*np.pi*x)
def zone(a,b):
 sl=slice(round(rate*a),min(n,round(rate*b)))
 return sl,np.arange(sl.stop-sl.start)/rate
def band(x,lo,hi):
 return sosfilt(butter(3,[lo,hi],fs=rate,output='sos',btype='bandpass'),x)
def wind(t,lo,hi):
 x=band(rng.standard_normal(len(t)),lo,hi)
 return x/(x.std()+1e-8)
def put(sl,x,pan=0):
 mix[sl,0]+=x*np.sqrt(1-pan)
 mix[sl,1]+=x*np.sqrt(1+pan)
def vol(t,points):
 return np.interp(t,*zip(*points))
def hit(a,f,decay,gain,pan=0):
 sl,t=zone(a,a+decay*7)
 x=wind(t,max(31,f*.53),min(13000,f*2.36))
 put(sl,gain*np.exp(-t/decay)*smooth(t/.0014)*(.39*x+sin(f*t)+.35*sin(2.71*f*t)),pan)
def surge(a,b,gain,lo,hi,pan=0):
 sl,t=zone(a,b)
 put(sl,wind(t,lo,hi)*gain*sin(t/(2*(b-a)))**2,pan)
# Wide rain and a lower strand of wind. Closing the driver's door changes the spectrum.
for side in [-.86,.86]:
 sl,t=zone(0,60)
 gusts=.76+.17*sin(.233*t+side)+.24*sin(.081*t-.11*side)
 level=vol(t,[(0,.94),(8,1.12),(11,1),(11.38,.51),(15.8,.63),(16,1),(24,1),
  (26,.27),(32,.22),(33.16,.86),(45,1.14),(49.6,.93),(50,.21),(55,.27),(58,.66),(60,.19)])
 put(sl,(wind(t,680,9600)*.011+wind(t,145,791)*.012)*level*gusts,side)
 put(sl,wind(t,52,273)*level*gusts*.015,side*.65)
for i in range(660):
 a=rng.uniform(.019,59.87)
 if 24.9<a<32.97:continue
 hit(a,rng.uniform(682,4270),rng.uniform(.003,.019),rng.uniform(.001,.016),rng.uniform(-.99,.99))
for a in [2.12,10.99,17.13,35.28,44.71]:
 surge(a,a+3.19,.025,29,139)
 surge(a+.38,a+3.68,.013,110,1450,.36)
# A paired marine whistle. The interrupted last call resolves after the reveal.
def horn(a,sec,gain,pan=0,cut=False):
 sl,t=zone(a,a+sec+(.06 if cut else 1.1))
 gate=smooth(t/.166)*smooth((sec-t)/(.036 if cut else .241))
 air=wind(t,44,780)
 x=0
 for offset,amp in [(0,1),(4.18,.36),(6.94,.25)]:
  f=109.37*2**(offset/12)
  ph=f*(t-.007*(1-np.exp(-17*t)))+.026*sin(2.76*t)+.019*sin(.73*t)
  x+=amp*(sin(ph)+.677*sin(ph*2)+.315*sin(ph*3)+.166*sin(ph*5))
 dry=gate*gain*(x+.093*air)
 put(sl,dry,pan)
 if not cut:
  for j,delay in enumerate([.287,.551,.78]):
   shift=int(rate*delay)
   echo=np.zeros_like(t);echo[shift:]=dry[:-shift]*.34/(j+1)
   put(sl,echo,-pan*.85)
horn(.348,2.12,.066,-.21)
horn(14.192,2.747,.073,.293)
horn(47.931,1.982,.087,-.146,True)
horn(56.722,2.48,.037,.13)
# Motor with a 3-pulse firing pattern, separate road and deck resonance.
sl,t=zone(1.86,32.76)
rpm=vol(t,[(0,1324),(4.9,1933),(5.14,1460),(7.6,2110),(10.12,1720),(12,1922),(14,1162),
 (18,1200),(20,843),(22,1166),(25,1360),(27.39,739),(29.9,725),(30.59,0),(31,0)])
turn=np.cumsum((rpm+13*wind(t,1,4)+7*sin(t*1.32))/(60*rate))
drive=sum(c*sin(turn*k+rng.uniform()) for k,c in [(1,.18),(2,.21),(3,.9),(4,.24),(6,.51),(9,.39),(12,.26),(18,.16),(24,.135),(36,.074)])
drive=np.tanh(drive+.16*wind(t,95,671)+.047*wind(t,706,4350)*(.86+.68*sin(turn*3)))
dry=drive*vol(t,[(0,0),(1.2,.024),(5.97,.104),(8,.114),(12.56,.12),(14,.019),(20,.044),
 (23,.062),(24,.135),(28,.091),(30,.052),(30.59,0)])
put(sl,dry,vol(t,[(0,.7),(5.7,.397),(9,.016),(22,-.16),(26,.072)]))
put(sl,band(np.roll(dry,3142),55,329)*.41,-.45)
for a in [8.75,9.42,10.186,24.71]:
 surge(a-.42,a+.65,.039,375,5900,-.36)
for a in [11.395,12.147,13.643,14.387]:
 surge(a,a+.353,.018,315,1710)
 hit(a+.343,259,.025,.041,.32)
# Quay bell, static on the receiver, the loading plate struck twice at the wheelbase interval.
for a in [.12,.296,19.73,20.221,21.55,22.07,37.684,38.16,39.138,39.637,41.14]:
 for f,g in [(893,.023),(1326,.009),(1996,.004)]:hit(a,f,.208,g,-.538)
for a in [22.09,22.67,39.77,40.232]:
 surge(a,a+.206,.026,780,3000,.6)
 hit(a,2428,.014,.049,.56)
for a in [26.1,27.38]:
 for f,g in [(57,.118),(119,.051),(313,.016)]:hit(a,f,.184,g)
 for dt in [.082,.169,.232]:hit(a+dt,823,.059,.028,-.24)
surge(29.56,30.378,.03,811,4279,.28)
for a,f in [(31.77,139),(32.21,68),(32.27,246),(33.21,191),(34.612,59),(36.383,168)]:
 hit(a,f,.101,.078)
for i in range(37):
 a=32.945+.061*i+.00053*i*i
 hit(a,689+22*(i%4),.038,.026,.591)
surge(34.59,37.31,.046,124,1441,.33)
# Bowed low strings. No dialogue, no sample libraries.
for a,b,notes,level in [(0,8.3,[38,45,51],.018),(6.71,16.65,[34,41,46],.021),
 (14.62,21.133,[33,40,46],.023),(19.67,27.41,[30,37,45],.019),
 (25.98,34.42,[31,38,46],.021),(32.032,40.31,[26,38,45],.025),
 (37.18,46.38,[33,39,45],.022),(44,50.02,[33,45,46,57],.023),(52.21,60,[26,38,45,53],.014)]:
 sl,t=zone(a,b)
 amp=smooth(t/1.46)*smooth((b-a-t)/(.14 if b==50.02 else 1.31))*level
 for j,note in enumerate(notes):
  f=440*2**((note-69)/12)
  ph=f*t+.028*sin(4.17*t+.19*j)+.097*sin(t*.38)
  put(sl,amp*(sin(ph)+.62*sin(1.005*ph)+.19*sin(2.001*ph)+.115*sin(3*ph)),.56*(-1)**j)
for i in range(41):
 a=4.368+1.209*i-.00428*i**2
 if 15.89<a<20 or 29<a<33:continue
 hit(a,54,.117,.08)
 hit(a+.214,83,.106,.035)
for a in [50.12,50.865,52.417,54.893,55.167]:
 hit(a,1467,.04,.018,-.77);hit(a+.004,562,.056,.016,-.31)
for i in range(2):
 sl,t=zone(0,1.67)
 ir=rng.standard_normal(len(t))*smooth((t-.013)/.03)*np.exp(-4.34*t)
 mix[:,i]+=fftconvolve(mix[:,i],ir*.00248)[:n]
 mix[:,i]=band(mix[:,i],29,16700)
sl,t=zone(0,60)
mix*=np.expand_dims(smooth(t/.058)*smooth((60-t)/1.23),1)
mix=np.tanh(mix*2.1)
write(sys.argv[1],rate,(mix*(25300/np.abs(mix).max())).astype(np.int16))
