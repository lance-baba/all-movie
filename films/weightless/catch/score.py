"""Original stereo synthesis with synchronized cloth, pressure, thunder and an answering motif."""
from pathlib import Path
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,fftconvolve,resample_poly
import numpy as n,sys
folder=Path(sys.argv[1])
fs=48000
t=n.arange(fs*27)/fs
music=n.zeros((len(t),2));air=music.copy();voice=air.copy();hit=air.copy()
rng=n.random.default_rng(124021)
def band(y,f):
 return sosfilt(butter(3,f,fs=fs,btype='bandpass',output='sos'),y)
def noise(x,a,b):
 y=band(rng.normal(size=len(x)),[a,b]);return y/(n.std(y)+1e-7)
def tone(p):return n.sin(p*n.pi*2)
def dur(d):return n.arange(int(fs*d))/fs
def put(buf,at,y,pan=0):
 i=round(fs*at);k=min(len(y),len(t)-i)
 if k<=0:return
 buf[i:i+k]+=y[:k,None]*n.sqrt([1-pan,1+pan])
def env(x,a,b):
 return n.minimum(1,x/a)*n.minimum(1,n.maximum(0,x[-1]-x)/b)
def spline(data):return n.interp(t,*zip(*data))
alt=spline([(0,.19),(2.1,.35),(2.55,.68),(3.9,.42),(5.1,.14),(6.1,.12),(6.9,.41),(8.61,.8),(10,.31),(11.8,.67),(12.55,.16),(13.46,.038),(14.1,.46),(15.76,.97),(16.65,.08),(17.31,.018),(18.27,.3),(19.93,.7),(21,.51),(22.4,.28),(23,.08),(27,.2)])
for ch in range(2):
 wind=noise(t,82,332)*.030+noise(t,392,1570)*.013+noise(t,2100,6500)*.0044
 air[:,ch]=alt*wind*(.95+.16*tone(t*.91)+.095*tone(t*2.74+ch))+.0023*noise(t,280,2300)
 x=dur(4.1)
 put(air,18.75,(noise(x,1100,6980)*.013+noise(x,282,1300)*.016)*env(x,1.5,1.49),-.85+1.7*ch)
def swoop(at,d,g,side=0):
 x=dur(d)
 z=n.exp(-((x/d-.58)*4.4)**2)
 y=noise(x,98,570)*.41+noise(x,780,3700)*.17+tone(251*x-78*x*x/d)*.15
 put(hit,at-.58*d,z*y*g,side)
for a in [(.62,.29,.014,-.15),(1.48,.44,.039,.26),(3.28,1.3,.15,-.46),(4.85,.83,.061,-.53),(6.63,.87,.109,.42),(7.02,.42,.09,.13),(8.53,1.5,.23,-.37),(10.12,1,.12,.36),(11.89,.93,.133,.3),(12.55,.39,.06,-.3),(13.66,.72,.081,-.34),(14.67,1,.1,.32),(15.72,1.19,.16,.38),(16.55,.42,.064,.22),(18.85,1.57,.13,-.29),(19.91,.85,.121,.46),(20.43,1.25,.11,.21),(22.24,1.13,.088,-.5)]:swoop(*a)
def bass(at,g,l=.67,f=58):
 x=dur(l);z=env(x,.005,l*.64)*n.exp(-x*4.81)
 put(hit,at,g*(tone(f*x-1.96*n.exp(-x*27))+.31*tone(2*f*x))*z)
def thunder(at,g):
 x=dur(2.61);z=n.exp(-2.04*x)*env(x,.004,.4)
 y=noise(x,42,127)*.72+noise(x,134,710)*n.exp(-x*7)*.58+noise(x,1260,7400)*n.exp(-x*26)*.44
 put(hit,at,g*z*y);put(hit,at+.14,g*z*y*.47,.57)
 bass(at+.021,g*1.85,1.64,46)
thunder(2.407,.27);thunder(7.83,.082)
x=dur(2.24)
put(hit,2.48,tone(1492*x-16*x*x)*.019*n.exp(-x*1.31)*env(x,.055,.48))
for a in [4.91,5.62,12.69,13.36,14.04,16.69,17.32]:
 bass(a,.147,.38,62);bass(a+.15,.086,.31,76)
x=dur(.34);put(hit,17.274,env(x,.002,.18)*n.exp(-22*x)*(.105*noise(x,105,1170)+.068*noise(x,1700,7500)))
bass(17.27,.53,.96,47)
def hz(m):return 440*2**((m-69)/12)
def pluck(at,m,g,d=2,pan=0):
 x=dur(d);f=hz(m)
 y=sum(a*tone(f*(k+.00035*k*k*k)*x)*n.exp(-x*(1.76+k*.41)/d) for k,a in [(1,.8),(2,.29),(3,.109),(4,.053),(6,.035)])
 y=y+.08*noise(x,1100,3300)*n.exp(-x*44)
 put(music,at,g*env(x,.009,d*.59)*y,pan)
def bow(at,m,g,d):
 x=dur(d)
 for i in [-1,1]:
  f=hz(m)*(1+i*.0023)
  y=sum(tone(k*(x*f+.022*tone(4.2*x))+1.37*k*i)/k**1.48 for k in range(1,7))
  put(music,at,g*y*env(x,min(.63,d*.37),min(.81,d*.48)),.64*i)
for a,m,g in [(0,74,.076),(.76,69,.052),(1.49,76,.052),(4.6,62,.041),(5.22,69,.04),(5.78,72,.029),(12.43,76,.036),(13.36,74,.077),(17.38,74,.111),(17.81,69,.092),(18.23,76,.078),(18.66,78,.073),(19.49,81,.078),(20.32,76,.051),(21.15,74,.067),(22,69,.054),(22.59,78,.086),(24.29,76,.065),(24.98,74,.079),(25.37,69,.043),(25.62,62,.048)]:pluck(a,m,g,2.81,rng.uniform(-.28,.28))
for a,d,notes,g in [(0,2.71,[38,57,64],.013),(2.52,3.6,[34,46,52,57],.018),(5.72,2.66,[38,57,60,64],.012),(7.58,3.5,[34,50,57,62],.019),(10,2.61,[36,48,52,57],.022),(13.7,3.03,[33,45,53,58],.022),(17.46,3.25,[38,50,57,66,69],.025),(19.58,2.98,[43,55,59,62,69],.022),(21.68,2.94,[45,52,57,61,64],.017),(24.09,3.21,[38,50,57,62,66],.019)]:
 for i,m in enumerate(notes):bow(a+i*.048,m,g,d)
for a,b,f,m in [(6.62,12.31,.289,[38,57,50,60]),(14.15,16.51,.204,[33,52,57,60])]:
 for k,when in enumerate(n.arange(a,b,f)):
  pluck(when,m[k%4],.067 if k%4==0 else .042,.33,.36*(-1)**k)
  if k%4==0:bass(when,.158)
duck=n.ones_like(t)
for j,at in enumerate([.12,1.66,3.89,5.01,22.94]):
 sr,x=wavfile.read(folder/f'v{j}.wav')
 y=resample_poly(x.astype('f')/32768,fs,sr)
 y=band(y,[98,6900])
 y=n.tanh(y*.112/(n.std(y)+1e-6))
 put(voice,at,y,.066 if j in [0,4] else -.04)
 end=at+len(y)/fs
 duck*=n.interp(t,[at-.21,at,end,end+.29],[1,.52,.52,1])
for ch in range(2):
 x=dur(1.45)
 ir=noise(x,200,4100)*n.exp(-x*4.5)*env(x,.041,.3);ir/=n.linalg.norm(ir)
 music[:,ch]+=fftconvolve(music[:,ch],ir)[:len(t)]*.26
 voice[:,ch]+=fftconvolve(voice[:,ch],ir)[:len(t)]*.123
blend=voice+(music+air)*duck[:,None]+hit
blend=n.tanh(blend*1.77)*env(t,.023,.86)[:,None]*.891
wavfile.write(folder/'mix.wav',fs,n.int16(blend*32766))
