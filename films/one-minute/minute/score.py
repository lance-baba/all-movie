import numpy as np, json,os
from pathlib import Path
from scipy import signal
from scipy.io import wavfile
os.chdir(Path(__file__).resolve().parent)
sr,speech=wavfile.read('speech.wav') if Path('speech.wav').exists() else (24000,np.zeros(188*24000,dtype=np.int16))
speech=speech.astype(float)/32768
duration=188
N=duration*sr
mix=np.zeros((N,2),dtype=np.float32)
rng=np.random.default_rng(109)
pi=np.pi
def at(a,x,vol=1,pan=.5):
 i=int(round(sr*a));n=min(N-i,len(x))
 if n<=0:return
 mix[i:i+n]+=x[:n,None]*vol*np.array([np.sqrt(2-2*pan),np.sqrt(2*pan)])
def time(d):return np.arange(round(sr*d))/sr
def noise(d,low,high):
 x=signal.sosfilt(signal.butter(2,[low,high],fs=sr,btype='bandpass',output='sos'),rng.normal(size=round(d*sr)))
 return x/(x.std()+1e-7)
def tone(a,n,v,decay=2.4,pan=.5,attack=.004,kind=0):
 x=time(min(11,decay*4.8));f=440*2**((n-69)/12);p=x*2*pi*f
 wave=x*0
 if kind==0:
  for k,amp in [(1,1),(1.0012,.34),(2.002,.36),(3.009,.17),(4.03,.1),(5.1,.04)]:
   wave+=amp*np.cos(p*k)*np.exp(-x*k**.55/decay)
 elif kind==1:
  for k,amp in [(1,1),(1.004,.53),(.996,.5),(2,.14),(3,.065)]:
   wave+=amp*np.sin(p*k+.046*np.sin(22*x))*np.exp(-x/decay)
 else:
  wave=np.sin(p-.8*np.exp(-x*19)+.21*np.sin(27*x))+.12*np.sin(2*p)+.052*noise(len(x)/sr,1100,3200)
  wave*=np.exp(-x/decay)
 wave*=v*(1-np.exp(-x/attack))*np.clip((x[-1]-x)*2,0,1)
 at(a,wave,1,pan)
# Three-note call and its reply, first played by the ferry horn.
for a in [7.7,50.9,121.6,183.25]:
 x=time(4);swell=(1-np.exp(-x*5))*np.minimum(1,np.exp(-(x-1.55)*2.2))
 for freq in [139,207.8,277.5,414.4]:
  at(a,np.sin(x*2*pi*freq+.2*np.sin(x*9))*swell,.028*140/freq,.34)
for a,n in [(8,46),(14,41),(20,43),(25,39),(61,46),(66,41),(71,43),(76,39),(82,41),(91,43),(97,39),(103,41),(108,43),(113,41),(121,39),(127,46),(133,41),(142,43),(146,39),(151,46),(156,41),(161,43),(168,39),(173,41),(178,46),(184,46)]:
 for i,offset in enumerate([-12,0,7,14,19]):
  tone(a+i*.137,n+offset,.014 if i else .021,3.6,.22+i*.13,.69,1)
 if a in (8,61,91,121,146,168,178):
  for i,(off,lag) in enumerate([(16,0),(19,1.2),(14,2.12),(12,4.33),(7,5.5)]):
   tone(a+lag,n+off,.06 if a in (8,146,178) else .043,2.15,.38+i*.05)
for d,g in [(.17,.17),(.33,.13),(.52,.08)]:
 k=round(d*sr);mix[k:]+=g*mix[:-k,::-1]
t=time(duration)
for i in [0,1]:
 wave=.66+.22*np.sin(t*1.3+i*.51)+.12*np.cos(t*3.7+i)
 mix[:,i]+=wave*(noise(duration,110,410)*.025+noise(duration,410,4900)*.009)
 mix[:,i]+=.006*noise(duration,52,100)
for a in [18,61,96,106.96,111.46,126.5,146.5,152]:
 for off in [0,.12,.2]:
  x=time(.32);at(a+off,noise(.32,730,7900)*np.sin(pi*x/.32)**3,.019,.22+off*2)
for a in range(71,78):
 x=time(.21);at(a,(np.cos(x*2*pi*(1740+220*(a%2)))+noise(.21,1100,5200)) *np.exp(-x*60),.073,.4)
for a in [29.1,41.5,46.3,56.8,116,161.9,164.6,168.8,180.8]:
 x=time(.16);at(a,noise(.16,650,4200)*np.exp(-x*19),.059)
# Dialogue ducking and room tails
env=np.interp(t,np.arange(0,duration,.05),np.std(speech.reshape(-1,1200),axis=1))
duck=signal.sosfilt(signal.butter(2,2.7,fs=sr,output='sos'),np.minimum(1,env*17))
mix*=(1-.4*np.clip(duck,0,1))[:,None]
at(0,speech,.93)
for a,v,pan in [(.053,.054,.23),(.098,.041,.72),(.181,.028,.49)]:at(a,speech,v,pan)
mix*=np.minimum(np.clip(t*7,0,1),np.clip((duration-t)/2.3,0,1))[:,None]
wavfile.write('mix.wav',sr,(np.tanh(mix*1.6)*32100).astype('int16'))
