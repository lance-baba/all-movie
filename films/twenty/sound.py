"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=32000;N=180*sr
rng=np.random.default_rng(710)
dry=np.zeros((N,2),np.float32);room=np.zeros_like(dry)
pi=np.pi
def clock(d):return np.arange(round(d*sr))/sr
def noise(d,lo,hi):
 raw=rng.standard_normal(round(d*sr))
 band=sosfilt(butter(3,[lo,hi],btype='bandpass',fs=sr,output='sos'),raw)
 return band/np.sqrt(np.mean(band**2)+1e-9)
def place(t,x,vol,pan=0,wet=.26):
 i=round(sr*t);n=min(len(x),N-i)
 if n<=0:return
 sig=x[:n]*vol
 for k,s in enumerate([-1,1]):
  y=sig*np.sqrt(1+pan*s)
  dry[i:i+n,k]+=y
  room[i:i+n,k]+=y*wet
def swell(t,d,lo,hi,v,p=0,a=.21,b=.34):
 x=clock(d);u=x/d
 env=np.minimum(1,np.minimum(u/a,(1-u)/b))
 place(t,noise(d,lo,hi)*np.sin(env*pi/2)**2,v,p)
def key(t,f,d=5,v=.13,p=0):
 x=clock(d)
 y=np.zeros_like(x)
 for i,(rate,gain) in enumerate([(1,1),(2.001,.42),(3.013,.23),(4.036,.096),(5.02,.061),(6.21,.03)]):
  y+=gain*np.sin(2*pi*f*rate*x)*np.exp(-x*(3.1+i*1.1)/d)
 y*=np.minimum(1,x*128)*np.minimum(1,(d-x)*12)
 place(t,y,v,p,.53)
# Scored independently of the picture, with the same cue clock as the WebGL version.
import sys
def note(t,n,v=.117,d=6):
 key(t,440*2**((n-69)/12),d,v,rng.uniform(-.33,.33))
def bowed(t,d,root,v=.05):
 for h,weight in [(0,1.),(7,.55),(12,.48),(19,.16),(26,.1)]:
  f=440*2**((root+h-69)/12)
  x=clock(d)
  env=np.sin(x/d*pi)**1.52
  y=np.sin(2*pi*x*f+.18*np.sin(x*24)+np.sin(x*2.17)+rng.random()*4)+.52*np.sin(2*pi*x*(f+.32)+np.sin(x*2.4))
  place(t,y*env,v*weight,rng.uniform(-.66,.66),.5)
def hit(t,v):
 x=clock(3);place(t,(np.sin(2*pi*(x*43+8*(1-np.exp(-x*8))))+.4*np.sin(2*pi*x*88))*np.exp(-x*2.4)*np.minimum(1,x*72),v)
 swell(t,.88,42,150,v*.32,.24,.03,.83)
def beds(a,b,g,bands):
 for lo,hi,scale in bands:
  for side in (-1,1):
   d=b-a;x=clock(d)
   env=np.minimum(1,np.minimum(x*2,(d-x)*2))*(.79+.18*np.sin(x*2.4+side)+.11*np.cos(x*.71))
   place(a,noise(d,lo,hi)*env,g*scale,.83*side,.12)
def buckle(a):
 for dt,f in [(0,1050),(.057,746),(.082,2800)]:
  x=clock(.21)
  place(a+dt,(np.sin(x*2*pi*f)+.58*noise(.21,2100,7100))*np.exp(-x*68)*np.minimum(1,x*630),.19,-.25)
def drops(a,b,n,v):
 for t in rng.uniform(a,b,n):
  x=clock(.102)
  f=rng.uniform(830,2260)
  sig=(np.sin(x*2*pi*(f+7200*x))+.57*noise(.102,1900,5400))*np.minimum(1,x*2400)*np.exp(-x*rng.uniform(57,168))
  place(t,sig,rng.uniform(.19,1)*v,rng.uniform(-.86,.86))
def bird(a,pan):
 for j in range(3):
  x=clock(.24)
  y=np.sin(pi*2*x*(2250-450*j+710*np.sin(x*9)))*np.sin(x/.24*pi)**2
  place(a+.27*j,y,.021,pan,.85)
for a,b,v in [(0,6.5,.033),(7,14,.043),(14,31,.017),(31,44,.027),(44,55,.015),(54,76.4,.04),(78,90.8,.042),(91,96.6,.008),(97,109.5,.039),(109.5,114.7,.012),(115.7,128.4,.018),(129.25,145.3,.028),(146.25,159.5,.015),(159.6,177.4,.013)]:
 beds(a,b,v,[(56,257,1.),(330,1450,.28)])
for a,d,v in [(1,4,.016),(6.9,6,.032),(22,6,.008),(30,10,.021),(43.6,6.6,.031),(58,9,.027),(66,6,.042),(70,6.8,.072),(78,7,.04),(96.9,9,.038),(119,8,.018),(134,10,.032),(151,6,.012)]:
 swell(a,d,280,1080,v,-.42)
 swell(a,d,920,3000,v*.3,.61)
for t in [.14,2.82,7.28,30.85,56,61.9,67,71.16,80.6,83.7,97,115.84,123,134.48]:
 hit(t,.31 if t<12 or 60<t<90 else .173)
# Gravel, harness, water and near silence at the table.
for t in [16.24,29.31,154.3,163.1]:bird(t,-.61 if t<40 else .51)
for t in [20.49,129.53]:
 swell(t-.36,.78,390,5400,.047,-.32)
 buckle(t)
for j,t in enumerate([25.13,25.88,26.57,27.3,28.01,28.84,29.66,30.48,53.3,54.23,55.17,56.14,57.22,58.45,59.73,61.18,116.27,117.25,118.4,119.6]):
 p=(-1)**j*.36;v=.088 if t<57 or t>115 else .048
 swell(t,.4,61,233,v,p,.05,.92)
 swell(t,.31,690,4780,v*.38,p,.097,.82)
 for m in range(6):swell(t+rng.random()*.25,.05,1850,5100,v*.17,p,.04,.9)
beds(43.54,50.36,.021,[(230,1970,1),(1500,6450,.47)])
swell(49.83,.47,970,6200,.045,.3)
for a,b,g in [(77.81,90.82,.031),(96.95,103.32,.019),(109.34,114.87,.012),(139.8,145.1,.018),(146.33,151.7,.007)]:
 beds(a,b,g,[(410,2500,1),(1550,9050,.81)])
 drops(a,b,round((b-a)*18),g*2.)
beds(83.34,85.41,.092,[(87,615,1.),(620,3360,.69)])
drops(0,2.77,24,.038);drops(122.9,127.9,20,.033)
# Cyclic falling fifth and a delayed resolution.
for a,d,n,v in [(0,6.6,35,.064),(7,8.3,38,.061),(13,11,40,.039),(21,12,43,.048),(30,12,38,.062),(37,9,46,.045),(44,9,43,.034),(51,12,38,.049),(56,11,34,.059),(62,10,31,.072),(67,9,33,.061),(78,10,31,.046),(96.7,9,33,.054),(101,9,34,.06),(109,6,33,.034),(116,11,38,.047),(128,9,36,.052),(134,12,34,.066),(146,9,43,.042),(152,11,38,.052),(159,12,43,.057),(165,13,38,.044)]:bowed(a,d,n,v)
for a,mel in [(7.33,[69,62,65]),(14.5,[69,62,65,64,60]),(25.43,[67,62,65]),(32.2,[57,60,62]),(38.3,[69,74,72]),(45,[67,62,65]),(51.25,[69,62]),(58.75,[58,57]),(67.11,[50]),(86,[53,57]),(93.1,[74]),(98,[57,62,61]),(104,[60,57]),(111,[69,62]),(118.46,[69,62]),(124,[53,60]),(129.48,[65,64]),(135.13,[50,57,58]),(141.45,[69,62]),(146.59,[67,62,65]),(152.8,[69,62,65,64]),(160.33,[67,62,65,64]),(167.26,[57,62,69]),(173,[62])]:
 for j,n in enumerate(mel):note(a+j*1.76,n,.086 if n>=65 else .121,7 if a<173 else 6)
for j in range(14):
 t=56.08+j*1.31-.028*j*j;hit(t,.082+.004*j)
for ch in range(2):
 x=clock(3.82)
 ir=noise(3.82,135,3820)*np.exp(-x*1.84);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
dry+=room
mix=np.tanh(1.93*dry)*.925
mix[-sr*4:]*=np.linspace(1,0,sr*4)[:,None]
wavfile.write(sys.argv[1],sr,(mix*32767).astype('int16'))
print('peak, rms',abs(mix).max(),np.sqrt((mix**2).mean()))
