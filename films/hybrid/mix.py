"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=32000;N=180*sr
rng=np.random.default_rng(67213)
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
# Instrument bank inherited from twenty/sound.py.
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
# Four cells return at the same point in the farewell, in a different register.
from pathlib import Path
from scipy.signal import resample_poly
out=Path(sys.argv[1])
for a,b,gain in [(0,8.4,.028),(8.5,14.4,.036),(14.5,29.8,.018),(30,43,.015),(43,52.7,.021),(53,68.3,.039),(68,85.4,.043),(85.5,95,.017),(95,107.5,.034),(107.6,115,.023),(115,119.2,.031),(120,135.3,.018),(135.4,154.8,.033),(155.4,158,.027),(160,174.5,.017)]:
 beds(a,b,gain,[(61,232,.86),(317,1357,.33)])
for a,b,g in [(0,8.3,.013),(67.9,77.8,.026),(77.8,85.3,.048),(94.74,100,.03),(100,105,.052),(114.8,119.8,.027),(125,135,.008),(135.3,145.6,.028),(151,155.2,.009)]:
 beds(a,b,g,[(345,2500,.81),(2100,7400,.55)])
 drops(a,b,int(23*(b-a)),g*1.36)
for a,b in [(77.66,85.51),(99.87,105.)]:
 beds(a,b,.066,[(120,495,1),(620,3750,.66)])
 for t in np.arange(a,b-.42,.346):swell(t,.38,340,4900,.057,rng.uniform(-.9,.9))
for a in [2.78,8.23,14.53,30,38.6,48.14,52.66,57.95,63,67.87,77.82,85.36,94.7,104.88,109.97,120,124.94,135.62,145.6,151,160,169.3]:
 hit(a,.313 if a in [2.78,67.87,85.36,120,145.6] else .19)
for a in [0,2.87,20.08,43.3,124.83,130.6]:
 for j in range(11):
  v=a+j*.181
  swell(v,.15,186,1537,.022*rng.uniform(.42,1.48),.34,.7,.26)
for a in [131.31]:buckle(a)
for a in [16.5,23.5,54.26,161.63,166.1]:bird(a,rng.uniform(-.73,.73))
for a in [8.25,30.36,43.8,51.63,58.74,62.8,65.7,69.3,78.6,96.5,105,116.1,135.5,141.4,150.6,165.76]:
 swell(a,3.6,133,1140,.048,rng.uniform(-.65,.65))
for a in [18,26,44,54,95,115,126,135.7,140.55]:
 for j in range(5):
  t=a+.73*j+rng.uniform(-.067,.067)
  swell(t,.27,86,347,.114,(-1)**j*.38,.08,.91)
  swell(t,.32,533,4791,.055,(-1)**j*.38,.11,.86)
for a,d,root,g in [(0,9,35,.04),(8.45,7,38,.065),(14,11,43,.043),(23.8,8,38,.042),(30,8,34,.058),(37.8,10,36,.054),(45.9,8.3,31,.047),(52.8,7,38,.041),(58,9,34,.062),(67.9,11,31,.061),(73,12,33,.039),(85.33,10,30,.066),(93,11,34,.054),(101,10,31,.053),(110,9.4,33,.055),(119.7,8,38,.068),(126,10,43,.043),(134,9,36,.049),(141,9,33,.056),(146,11,31,.058),(159,7,43,.044),(165,10,38,.051),(172,8,38,.047)]:
 bowed(a,d,root,g)
for a,mel in [(3,[50,57]),(8.44,[62,69,65]),(14.6,[69,62,65,64]),(25.72,[69,62]),(30,[50,57,62]),(38.63,[63,57]),(43.17,[60,55]),(48,[55,62,65]),(53.25,[57,64]),(58.04,[65,64]),(63.3,[58]),(85.5,[61,66,69]),(94.6,[58,53]),(105.1,[60,55]),(110.2,[69,62]),(119.95,[69,62,65]),(125,[64,57,55]),(130.5,[62,67]),(135.49,[60,55]),(140.5,[69,64,62]),(146,[55,60]),(151,[57]),(160.1,[69,62,65,64]),(169.2,[69,62,65,64]),(174,[50,57,62])]:
 for j,m in enumerate(mel):note(a+j*1.32,m,.106,6 if a<174 else 3.2)
for a,b in [(31,38),(57,65),(69,85),(86,94),(96,108),(136,146)]:
 for j,t in enumerate(np.arange(a,b,.79)):
  hit(t,.117 if j%3==0 else .078)
  if j%2==1:swell(t,.079,1190,7812,.021,-.48,.07,.93)
for a in [1.59,97.88,99.66,118.48]:
 swell(a,.135,900,4100,.060,.3)
 swell(a+.045,.235,110,440,.075,-.25)
for ch in [0,1]:
 x=clock(2.39);ir=noise(2.39,146,4370)*np.exp(-x*2.84);ir[:1570]=0
 dry[:,ch]+=fftconvolve(room[:,ch],ir/np.linalg.norm(ir))[:N]
speech=np.zeros(N,'f');gain=np.ones(N,'f');cues=[]
for i,(a,txt,_) in enumerate(json.load(open('script.json'))):
 rate,x=wavfile.read(out/'speech'/f'{i}.wav');x=x/32768.
 x=sosfilt(butter(2,[76,10200],fs=rate,btype='bandpass',output='sos'),x)
 x=resample_poly(x,4,3)
 x=np.tanh(x*.182/x.std())
 x[:180]*=np.linspace(0,1,180);x[-390:]*=np.linspace(1,0,390)
 k=round(a*sr);j=k+len(x)
 assert not speech[k:j].any()
 speech[k:j]=x*(.91 if i in (33,34)else 1)
 gain[k:j]=.36
 r=min(k,round(.27*sr));gain[k-r:k]=np.minimum(gain[k-r:k],np.linspace(1,.36,r))
 gain[j:j+17600]=np.minimum(gain[j:j+17600],np.linspace(.36,1,17600))
 cues.append([a,round(j/sr,3),txt])
print('durations',len(cues),'min gap',min(b[0]-a[1]for a,b in zip(cues,cues[1:])))
Path('cues.json').write_text(json.dumps(cues,ensure_ascii=False,indent=1))
bed=np.tanh(dry*1.42)*gain[:,None]*.77
print('voice over bed (dB)',20*np.log10(speech.std()/bed.std()))
mix=np.tanh(bed+speech[:,None]*1.13)*.91
mix[-sr*4:]*=np.linspace(1,0,sr*4)[:,None]
wavfile.write(out/'mix.wav',sr,np.int16(mix*32767))
