"""All music and Foley synthesized here. Voice from the locked dialogue cues."""
from pathlib import Path
import os,json
import numpy as np
from scipy import signal as sig
from scipy.io import wavfile
D=Path(os.environ['D'])
S=24000
N=S*180
rng=np.random.default_rng(734)
pi=2*np.pi
music=np.zeros((N,2),dtype='f')
fx=np.zeros_like(music)
speech=np.zeros_like(music)
duck=np.ones(N,dtype='f')
def clock(s):return np.arange(round(s*S))/S
def insert(dst,y,at,gain,pan=0):
 i=round(at*S)
 if i>=N:return
 y=y[:N-i]
 dst[i:i+len(y),0]+=y*gain*np.sqrt(1-pan)
 dst[i:i+len(y),1]+=y*gain*np.sqrt(1+pan)
def noise(t,lo,hi):
 y=sig.sosfilt(sig.butter(3,[lo,hi],btype='bandpass',fs=S,output='sos'),rng.normal(0,1,len(t)))
 return y/(y.std()+1e-6)
def edge(t,a=.01,b=.02):return np.minimum(1,t/a)*np.minimum(1,(t[-1]-t)/b)
def hz(k):return 440*2**((k-69)/12)
def pad(at,keys,dur,level,slow=.76):
 t=clock(dur)
 amp=np.sin(np.pi*t/dur)**slow
 for i,k in enumerate(keys):
  for j in range(2):
   f=hz(k)*rng.uniform(.995,1.005)
   q=pi*f*t+.32*np.sin(t*2.41+i)+rng.uniform(0,6)
   y=(np.sin(q)+.34*np.sin(2*q+.1)+.111*np.sin(3*q)+.054*np.sin(5*q))
   insert(music,y*amp,at,level/(i+1)**.35,(-1 if j else 1)*rng.uniform(.18,.79))
def felt(at,k,level,dur=3.7,pan=0):
 t=clock(dur)
 f=hz(k)
 y=np.zeros(len(t))
 for h,c in [(1,1),(2,.39),(3,.2),(4,.082),(5,.033),(7,.032)]:
  q=pi*f*t*h*(1+.00017*h*h)
  y+=c*(np.sin(q)+.48*np.sin(q*1.0018))*np.exp(-t*(1.53+h*.22))
 y+=noise(t,250,880)*np.exp(-t*54)*.09
 insert(music,y*edge(t,.006,.15),at,level,pan)
def thump(at,level=.23,f=48,length=1.6):
 t=clock(length)
 b=np.sin(pi*(f*t+1.97*(1-np.exp(-t*32))))
 y=(b+.52*np.sin(pi*(1.98*f*t+1.84*(1-np.exp(-t*18)))))*np.exp(-t*4.4)
 insert(fx,(y+noise(t,44,124)*np.exp(-t*3.1)*.31)*edge(t,.005,.12),at,level)
def air(at,dur,level,lo=70,hi=300,shape=1):
 t=clock(dur)
 a=np.sin(np.pi*(t/dur)**shape)**1.6
 for side in (-1,1):
  insert(fx,noise(t,lo,hi)*a,at,level,side*.71)
def ping(at,f,level,dur=.4,pan=.2):
 t=clock(dur)
 insert(fx,(np.sin(pi*f*t)+.14*np.sin(pi*f*2*t))*edge(t,.013,.04)*np.exp(-t*2/dur),at,level,pan)
def hit(at,gain,shape=1,pan=0):
 t=clock(1.33)
 q=np.zeros(len(t))
 for h,weight,damp in [(102,.91,5),(224,.77,8),(346,.25,11),(513,.23,12),(872,.117,9),(1383,.124,17),(2454,.089,28)]:
  q+=np.sin(pi*h*shape*rng.uniform(.996,1.004)*t)*weight*np.exp(-t*damp)
 q+=noise(t,200,5000)*.34*np.exp(-t*110)
 for tt,g in [(0,1),(.061,.15),(.143,.088),(.218,.046)]:
  insert(fx,q*edge(t,.001,.1),at+tt,gain*g,pan if tt==0 else -pan)
def motor(at,dur,level):
 t=clock(dur)
 env=np.sin(np.pi*t/dur)**.45
 q=pi*(97*t-11*np.sin(pi*t/dur))
 insert(fx,(np.sin(q)+.43*np.sin(q*2)+.18*np.sin(q*4)+.064*noise(t,350,5100))*env,at,level)
for i,(at,end,text) in enumerate(json.loads(Path('cues.json').read_text())):
 sr,y=wavfile.read(D/f'voice/{i}.wav')
 assert sr==S
 y=y/32768.
 y=sig.sosfilt(sig.butter(2,78,'highpass',fs=S,output='sos'),y)
 y=y+.11*sig.sosfilt(sig.butter(2,[1600,4200],'bandpass',fs=S,output='sos'),y)
 y=np.tanh(y/(y.std()+.00001)*.32)
 gain=.38 if i not in (9,35,36,38) else .338
 insert(speech,y,at,gain)
 for tt,g,pan in [(.029,.047,-.32),(.061,.032,.4),(.12,.016,-.44)]:insert(speech,y,at+tt,gain*g,pan)
 left=round((at-.24)*S);right=round((end+.38)*S)
 duck[left:right]=np.minimum(duck[left:right],np.interp(np.arange(left,right)/S,[at-.24,at,end,end+.38],[1,.58,.58,1]))
# D minor. The five-note call returns in a major harmony over the final manifest.
for a,keys,dur,vol in [
 (1.8,[38,45,52,62],12,.027),(10,[34,41,57,60],12,.024),
 (23,[38,45,53,57],10,.02),(30,[33,45,52,58],12,.025),
 (42,[46,53,62,69],11,.02),(48,[41,48,57,64],13,.024),
 (57,[36,43,55,62],12,.023),(64,[38,45,50,57],6,.019),
 (69,[31,38,50,57],11,.033),(75,[34,41,52,57],12,.023),
 (82,[33,45,53,60],12,.026),(90,[33,45,52,58],10,.025),
 (96,[38,45,53,64],12,.026),(104,[34,41,53,57],12,.023),
 (116,[38,50,57,64],11,.023),(121,[31,43,58,62],13,.027),
 (129,[34,46,53,60],10,.03),(136,[33,45,57,64],12,.028),
 (142,[33,40,52,58],9.2,.033),(165.6,[38,45,54,61,69],11,.035),(171,[31,43,54,59,62],8.9,.031),
 (174,[38,45,54,57,64],6,.026)]:
 pad(a,keys,dur,vol)
for at,base,amp in [(27,62,.036),(43,69,.042),(49,62,.067),(55,65,.045),(100,62,.05),(110,58,.046),(118,62,.043),(166.32,62,.059),(172.2,69,.069)]:
 for j,(q,n) in enumerate(zip([0,.55,1.1,2.31,3.16],[0,7,12,4 if at>160 else 3,2])):
  felt(at+q,base+n,amp*(1-.09*j),pan=(-1)**j*.31)
for begin,end,k,dt in [(69,88,38,.65),(88,99,33,.48),(121,132,38,.61),(132,141,34,.37),(141,151,33,.265)]:
 for i,t in enumerate(np.arange(begin,end,dt)):
  felt(t,k+[0,12,7,12,0,12,10,7][i%8],.038,1.44,(-1)**i*.22)
  if not i%4:thump(t,.105,hz(k)/1.38)
# Reverberation of only the music bus, preserving the knocks.
for side in range(2):
 t=clock(3.2);ir=rng.normal(0,1,len(t))*np.exp(-t*2.05)*edge(t,.085,.2)
 ir/=np.linalg.norm(ir)
 music[:,side]+=sig.oaconvolve(music[:,side],ir,mode='full')[:N]*.38
for start,end in [(0,40),(39,70),(68,116),(115,152),(153,165.4),(166,180)]:
 air(start,end-start,.009,44,198)
for at in [3,6,11,16,25,30,34,39,49,69,74,78,82,86,90,94,99,103,108,112,120,129,134,138,142,146,151,170,174]:
 air(max(0,at-1.4),2.51,.011,62,374)
for at in [.18,.59,1.01,20.24,20.64,21.91,22.24,22.6,60.08,60.41,60.74,64.38,64.75,157.75,158.14,158.55,165.62,166.14]:
 hit(at,.182 if at<2 or at>=157 else .108,1.33 if 60<at<66 else 1.0,-.13 if at<160 else .16)
for at in [3.22,74.13,75.25,76.37,78.6,79.72,81.1,89.1,135,135.61,136.22,136.83,137.44]:
 ping(at,554,.054,.21);ping(at+.133,369.99,.041,.17)
for at in [90.59,171.38]:
 ping(at,587.33,.063);ping(at+.143,880,.053);ping(at+.297,1174.66,.041)
for at,dur in [(16,.92),(30.11,1.71),(36.17,.98),(39.48,1.98),(82.39,2.95),(86.59,1.83),(99.48,1.8),(120.52,2.36),(129.26,4.1),(141.96,1.43)]:motor(at,dur,.032)
for at in [6.06,25.37,69.77,88.39,94.24,101.11,112.21,120.06,129.41,138.69,143.35,151.16]:
 thump(at,.215 if at!=151.16 else .43)
 hit(at,.138 if at!=151.16 else .26,.61)
for t in [7.1,25,69.77,95,112,129.6,143.3,147.2]:
 air(t-.41,3.9,.026,40,125,1.4)
 for u in rng.uniform(.01,2,6):
  air(t+u,.46,.006,700,3700)
for u in [.1,.32,.51,.72]:
 ping(138+u,810-510*u,.027,.17)
t=clock(9.1)
insert(fx,(np.sin(pi*(47*t+1.7*t*t))+.36*np.sin(pi*(94*t+3.4*t*t)))*np.sin(t*np.pi/9.1)**1.4,142,.084)
air(146.2,5.05,.032,170,1410,4)
# Make space for the response.
allsec=clock(180)
hush=np.interp(allsec,[0,151,152.9,165.4,165.7,179.9],[1,1,.015,.015,1,1])
music*=hush[:,None]
mix=speech+music*duck[:,None]+fx*(.44+.56*duck[:,None])
mix*=edge(allsec,.038,1.88)[:,None]
peak=abs(mix).max()
print('mix raw peak',peak,'SNR proxy',20*np.log10(speech.std()/music.std()))
wavfile.write(D/'mix.wav',S,(np.tanh(mix*1.22)*32400).astype('int16'))
