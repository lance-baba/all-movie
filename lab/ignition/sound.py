"""48 kHz original procedural stereo mix. Input is the 24 Hz shot clock."""
import numpy as np,sys
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io.wavfile import write
R=48000
t=np.arange(30*R)/R
rng=np.random.default_rng(840712)
pi=np.pi
def band(x,a,b):
 return sosfilt(butter(3,[a,b],fs=R,btype='bandpass',output='sos'),x)
def noise(a,b,n=len(t)):
 q=band(rng.normal(size=n),a,b)
 return q/q.std()
def fade(a,b,u=t):
 r=np.clip((u-a)/(b-a),0,1)
 return r*r*(3-2*r)
def gate(a,b,c,d):return fade(a,b)*fade(d,c)
def tone(f):return np.sin(2*pi*f)
def bell(x,w):return np.exp(-((t-x)/w)**2)
mix=np.zeros((2,len(t)))
def add(x,pan=0):
 mix[0]+=x*np.sqrt(1-pan);mix[1]+=x*np.sqrt(1+pan)
for k,p in enumerate([-.83,.83]):
 rain=gate(-1,.06,14.75,15.5)*(.79+.17*tone(.34*t+p)+.48*bell(9.7,.93))
 add((noise(470,8700)*.011+noise(100,880)*.013+noise(3200,7800)*.004)*rain,p)
 add((noise(140,1560)*.009+noise(1700,4900)*.003)*gate(14.7,15.65,29.25,30)*(.84+.3*tone(.33*t+p)),p)
# Individual transients on metal, contactors and engine shutdown
def hit(at,level,center,length,pan=0):
 i=int(R*at);n=min(int(length*R*6),len(t)-i)
 u=t[:n];k=level*np.exp(-u/length)
 q=k*(noise(max(26,center*.43),min(12800,center*2.6),n)*.53+tone(u*center)*.52)
 mix[0,i:i+n]+=q*(1-pan);mix[1,i:i+n]+=q*(1+pan)
for i in range(520):
 hit(rng.uniform(0,15),rng.uniform(.003,.022),rng.uniform(530,4000),rng.uniform(.004,.026),rng.uniform(-1,1))
for at,f,v in [(.696,1440,.119),(.745,364,.16),(.76,79,.155),(1.05,320,.14),(1.12,130,.165),(4.78,247,.105),(4.85,65,.159),(26.65,89,.09),(27.16,211,.12),(27.23,94,.172),(28.11,1360,.041),(28.83,935,.033)]:
 hit(at,v,f,.022 if f>200 else .059)
starter=gate(1.06,1.14,1.55,1.77)
add(starter*(noise(152,2880)*.034+tone(180*t+15*(t-1)**2)*.043)*(.76+.26*tone(11*t)))
rpm=np.interp(t,[0,1.38,1.78,2.6,3.7,4.9,5.5,6.5,8.8,10.2,11.6,12.7,14.85,15.4,21.5,24,26.87,27.27],[130,300,1450,871,723,781,1094,987,1400,1880,1670,1520,1970,866,838,721,734,0])
rpm+=noise(.9,4.3)*8+9*tone(.6*t)+6*tone(2.78*t)
angle=np.cumsum(rpm/(60*R))
v=gate(1.34,1.74,26.98,27.37)*(.087+.065*bell(1.96,.36)+.04*bell(6,.6)+.051*bell(13.77,1.63)-.039*fade(14.89,15.51))
fires=np.zeros_like(t)
for n,g in [(1,.17),(2,.44),(3,.3),(4,.81),(5,.19),(6,.29),(8,.43),(9,.13),(12,.26),(16,.16),(20,.103),(24,.072),(28,.038)]:
 fires+=g*tone(angle*n+rng.random())
fires=np.tanh(fires*1.11)
air=noise(49,525)*(.15+.09*tone(angle*4))+.061*noise(650,2650)
add((fires+air)*v,-.09)
add(np.roll(band(fires,50,305),4100)*v*.252,.45)
add(.021*noise(104,545)*gate(5.4,7.9,14.87,15.27))
for at,amp in [(9.68,.1),(11.56,.048)]:
 splash=gate(at-.84,at-.16,at+.1,at+.89)
 for pan in [-.75,.75]:
  add((noise(240,2400)*.48+noise(2700,8600)*.25)*amp*splash,pan)
 for i in range(75):hit(at+rng.normal()*.32,.029,rng.uniform(305,2220),.008,rng.uniform(-.84,.84))
for i in range(78):
 hit(rng.uniform(19.56,24.91),rng.uniform(.003,.021),rng.uniform(106,1256),.012,-.52)
for a in [15.58,15.84,17.88,21.2,22.05,27.75,28.02,28.28]:
 u=t-a;f=rng.uniform(1500,2650)
 add(.012*gate(a,a+.051,a+.088,a+.216)*tone(u*f+u*u*361+6*tone(u*6.81)),rng.uniform(-.76,.76))
# Resonant struck strings, sustained harmonics. Same melody opens into major at the cut.
for start,notes in [(0,[38,45,52,53,57]),(3.75,[34,41,48,53,57]),(7.5,[31,38,46,53,57]),(11.25,[33,40,47,52,55]),(15,[41,48,52,57,60]),(18.75,[36,43,52,55,62]),(22.5,[34,41,50,53,60]),(26.25,[41,48,52,57,60])]:
 for j,note in enumerate(notes):
  f=440*2**((note-69)/12)
  u=t-start
  add((tone(f*u)+tone(f*1.002*u)*.58+tone(f*u*2.007)*.21)*gate(start-.53,start+.75,start+3,start+5.31)*(.017 if j<2 else .011),.25*(-1)**j)
 for j,k in enumerate([1,3,2,4]):
  at=start+j*.9375+.23;u=np.maximum(t-at,0)
  f=440*2**((notes[k]+12-69)/12)
  x=(tone(f*u)+.43*tone(2.001*f*u)+.166*tone(3.005*f*u))*(1-np.exp(-u*90))*np.exp(-u*1.73)
  add(x*(.041 if start>=15 else .026),(-.4 if j%2 else .4))
for ch in mix:
 u=t[:R*2];ir=rng.normal(size=len(u))*np.exp(-u*4.57)*fade(.013,.024,u)
 ch+=fftconvolve(ch,ir*.0015)[:len(t)]
mix*=gate(0,.063,29.05,30)
mix=np.tanh(mix*1.83)
write(sys.argv[1],R,(mix.T*(29500/np.abs(mix).max())).astype('int16'))
