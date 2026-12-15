import numpy as np,os,json
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly,fftconvolve
from pathlib import Path
from story import lines,duration
b=Path(os.environ['D']);fs=32000; rng=np.random.default_rng(720)
def time(n):return np.arange(round(n*fs))/fs
t=time(duration);bed=np.zeros((len(t),2),dtype='f'); voice=bed.copy();duck=np.ones_like(t,dtype='f')
def put(a,y,pan=0,out=bed):
 if a<0:return
 i=round(a*fs);z=out[i:i+len(y)]
 z+=y[:len(z),None]*np.sqrt([1-pan,1+pan])
def env(x,a,b):return np.clip(x/a,0,1)*np.clip((len(x)/fs-x)/b,0,1)
def band(x,lo,hi):return sosfilt(butter(3,[lo,hi],fs=fs,output='sos',btype='bandpass'),x)
def noise(x,lo,hi):
 n=band(rng.normal(size=len(x)),lo,hi);return n/(np.std(n)+1e-9)
def tone(x):return np.sin(x*2*np.pi)
def hz(n):return 440*2**((n-69)/12)
def string(a,n,d,g):
 x=time(d);f=hz(n)
 for j in [-1,1]:
  phase=x*f*(1+j*.0023)+.08*tone(x*.42)+.012*tone(4.4*x)
  y=sum(tone(k*phase+.1*k)/k**1.42 for k in range(1,7))
  put(a,y*g*env(x,min(1.9,d*.41),d*.43),j*.77)
def bell(a,n,g=.057,d=4):
 x=time(d);f=hz(n)
 y=sum(tone(f*x*(k+.00019*k*k))*np.exp(-(3+k)*x/d)/k**1.7 for k in [1,2,3,4,6])
 put(a,g*(y+.057*noise(x,1210,6600)*np.exp(-77*x))*env(x,.006,.27),rng.uniform(-.48,.48))
def air(a,d,l,h,g):
 x=time(d)
 for j in [-1,1]:put(a,noise(x,l,h)*env(x,.27*d,.51*d)*g,.77*j)
def hit(a,g=1):
 x=time(2.75);y=tone(42*x-2*np.exp(-x*32))*.21+noise(x,34,132)*.114+noise(x,180,920)*.044*np.exp(-12*x)
 put(a,y*g*np.exp(-3.45*x)*env(x,.011,.54))
def pulse(a,f):
 x=time(.165);put(a,(tone(x*f)+.42*tone(1.998*x*f))*.042*env(x,.006,.08))
for a,n,d in [(1,38,9),(9,43,8),(15.4,34,6),(19,35,8),(25,31,10),(39.9,36,8),(46,33,8),(52,31,10),(64,38,7),(69,43,7),(76,34,8),(82,30,8),(87,35,7),(98.6,29,12),(108,28,6),(114,33,8),(125.7,38,6),(131.7,43,8),(138,34,7),(144.6,30,9),(151.4,38,8),(156,35,6),(165,29,8),(175.7,38,8),(181,34,8),(186,38,6)]:
 for i,k in enumerate([0,12,19,26 if a<75 or a>175 else 25]):
  string(a+i*.196,n+k,d,.0165 if i else .026)
for a,n in [(2.61,69),(4,76),(6.57,78),(10.87,69),(12.17,76),(14.2,78),(19.4,50),(25.56,46),(44.25,64),(64.6,69),(65.94,76),(67.9,78),(69.46,81),(72.5,76),(75,71),(75.85,70),(84.6,48),(88.57,35),(97.9,34),(109.14,43),(112.48,60),(119.3,47),(132.29,69),(133.16,76),(137,78),(145.21,34),(153.82,81),(157.12,77),(159.8,73),(166.92,35),(173.93,69),(175.96,76),(178.44,78),(182.58,62),(186.43,57),(190,50)]:bell(a,n,.084,5.3)
for a,stop,step in [(20,34,.86),(44,60,.47),(80,96,.63),(140,145,.78),(153,161,.53)]:
 for k,at in enumerate(np.arange(a,stop,step)):
  bell(at,[38,50,57,60][k%4],.063 if k%4==0 else .039,.48)
  if k%4==0:hit(at,.24)
for a in [0,2.28,6.5,18.6,25.64,48,59.58,64.27,74.8,88.29,119.46,139.75]:
 pulse(a,1052);pulse(a+.137,802)
for a in [15.72,100.04,116.47]:air(a,2.7,63,540,.043);hit(a+1.66,.63)
for a in [19,30.4,52.1,55.87,60.39,61.11,62.14,77.27,88.55,96.08,104.2,109.1,128.94,144.67,166.92,181.48,190]:hit(a,1.45 if a==60.39 else .53)
air(.01,2.27,400,6100,.013);air(53.9,6.75,47,490,.046);air(60.35,3.72,48,400,.116)
air(62.54,.77,520,7200,.05);air(63.44,.51,110,1820,.066)
air(124.5,5.8,81,1420,.058)
for a in np.arange(129.3,175.3,2.83):
 air(a,5.32,184,1607,.012);air(a+.39,3.21,940,5600,.004)
for a in [129.52,136,141.93,144.66,146,147.7,161.21]:
 air(a,2.6,140,1940,.052);air(a+.19,1.8,930,7820,.024)
for a in [132.47,133.74,134.86]:
 string(a,44,1.43,.04)
# Same two-note animal call reaches the audience twice.
x=time(2.25);f=89+34*tone(.35*x-.09)+23*np.exp(-((x-1.66)*6)**2)+1.8*tone(14*x)
phi=np.cumsum(f)/fs
roar=(sum(tone(phi*j+.12*j)*j**-.94 for j in range(1,12))+.28*noise(x,90,445))*(.58+.4*tone(x*.94-.1))*env(x,.21,.52)
put(123.46,.19*band(roar,260,2700));air(123.19,2.71,131,4340,.021)
put(162,.167*roar);put(162.29,.046*roar,.7)
for a in [182.93,186.46,188.1]:
 for z in [38,50,57,66]:bell(a,z,.055,6.5)
for i,(a,sid,line) in enumerate(lines):
 sr,y=wavfile.read(b/f'v{i}.wav')
 y=resample_poly(y.astype('f')/32768,fs,sr);y=band(y,80 if sid!=0 else 245,6700 if sid!=0 else 3430)
 y=np.tanh(.211*y/(np.std(y)+.0001))
 if sid==0:y=.91*y+.18*np.roll(y,242)*tone(time(len(y)/fs)*20)
 if i==0:y=band(y,270,3200)
 put(a,y,.09 if sid==3 else -.04,voice)
 lo=max(0,int((a-.17)*fs));hi=int(fs*(a+.29)+len(y))
 duck[lo:hi]=np.minimum(duck[lo:hi],np.interp(t[lo:hi],[a-.15,a,a+len(y)/fs,a+len(y)/fs+.29],[1,.47,.47,1]))
for ch in range(2):
 x=time(1.47);ri=noise(x,210,4100)*np.exp(-x*5)*env(x,.059,.43);ri/=np.linalg.norm(ri)
 bed[:,ch]+=.206*fftconvolve(bed[:,ch],ri)[:len(t)]
 voice[:,ch]+=.079*fftconvolve(voice[:,ch],ri)[:len(t)]
out=np.tanh((voice+bed*duck[:,None])*1.47)*env(t,.032,1.16)[:,None]
wavfile.write(b/'audio.wav',fs,np.int16(out*30500))
