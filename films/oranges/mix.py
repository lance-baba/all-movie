"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
cfg=dict(duration=21);sr=48000;N=round(cfg["duration"]*sr)
rng=np.random.default_rng(2026)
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

def note(t,n,v=.117,d=6):
 key(t,440*2**((n-69)/12),d,v,rng.uniform(-.33,.33))

def thump(t,f,v):
 x=clock(.35)
 place(t,np.sin(2*pi*(x*f+2*(1-np.exp(-x*84))))*np.exp(-x*22),v)
 swell(t,.12,145,1140,v*.38,0,.033,.96)
def rustle(t,d,v):
 for _ in range(int(d*44)):
  swell(t+rng.uniform(0,d),rng.uniform(.024,.129),rng.uniform(1100,2700),rng.uniform(3750,12300),v*rng.uniform(.05,.70),rng.uniform(-.5,.5),.08,.8)
def motor(t,d,f,v):
 x=clock(d)
 env=np.minimum(1,np.minimum(x/.11,(d-x)/.23))
 hz=f*(.5+.5*env+.14*x/d+.007*np.sin(37*x))
 ph=2*pi*np.cumsum(hz)/sr
 sig=.8*noise(d,312,3700)+.52*noise(d,120,540)+np.sin(ph)+.54*np.sin(2*ph)+.21*np.sin(4*ph)
 place(t,sig*env*v*(.91+.09*np.cos(x*54)),1,.12)
def pip(t,f):
 x=clock(.098)
 place(t,np.sin(2*pi*f*x)*np.minimum(1,x*520)*np.minimum(1,(.098-x)*99),.081,.12)
def pluck(t,n,v=.11,d=.35):
 x=clock(d);f=440*2**((n-69)/12)
 angle=2*pi*f*(x+.00044*(1-np.exp(-x*69)))
 y=np.sin(angle)+.67*np.sin(2*angle+.22)+.35*np.sin(3*angle+.36)*np.exp(-20*x)+.19*np.cos(5*angle)*np.exp(-43*x)
 place(t,y*np.exp(-4.91*x/d)*np.minimum(1,x*560),v,-.22)
def gliss(t,d,f,g,v,pan):
 x=clock(d);a=2*pi*np.cumsum(f+(g-f)*np.sin(x/d*1.57)**2)/sr
 place(t,(np.sin(a)+.24*np.sin(a*2.01)+.088*np.sin(a*3))*np.sin(x*pi/d)**.55,v,pan)
from scipy.signal import resample_poly
import os
from pathlib import Path
swell(0,21,120,1900,.0025)
for i,n in enumerate([62,66,69,73,74]):pluck(.07+i*.146,n,.12,.69)
for j,n in enumerate([38,45,47,42,43,45]):
 t=1.18+j*.615
 pluck(t,n,.083,.7)
 for k in [19,26]:pluck(t+.294,n+k,.035,.21)
rustle(1.42,.96,.042);rustle(5.6,.48,.039)
pluck(5.04,81,.097,.48);pluck(5.27,76,.06,.39)
swell(6.62,.77,145,1730,.038)
thump(7.27,95,.31);thump(7.43,402,.15);thump(7.49,253,.17)
for k in [50,57,66]:note(7.53,k,.049,1.04)
key(8.24,880,.89,.138,.45);key(8.65,659,1.13,.099,.45)
thump(9.01,235,.15);swell(9.08,.47,178,960,.043)
rustle(11.17,.61,.045);thump(11.82,131,.21)
for i,n in enumerate([50,54,57,62,66,69,74,78,81]):pluck(11.86+i*.164,n,.102,.56)
for j,n in enumerate([43,47,50,54,57]):pluck(13.5+j*.318,n,.073,.71)
for k in [38,50,57,61]:note(15.17,k,.033,1.74)
for j,n in enumerate([59,54,50]):pluck(18.46+j*.228,n,.09,.68)
key(19.28,1174,.72,.08)
rustle(19.6,.31,.038);thump(19.95,162,.10)
for j,n in enumerate([54,57,62,74]):pluck(20.03+j*.085,n,.115,.83)
# Keep Foley and facial animation on the original take's timebase.
offset=json.load(open('profile.json'))['source_in']/12
lip=np.zeros(624,'f')
bed=dry.copy()
reflections=room.copy()
for i,(t,b,sid,line) in enumerate(json.load(open('lines.json'))):
 t+=offset;b+=offset
 r,v=wavfile.read(f'v{i}.wav')
 x=resample_poly(v.astype(float)/32768,3,1)
 if i==7:x=resample_poly(x,112,100)
 audible=np.where(abs(x)>.009)[0]
 x=x[max(0,audible[0]-680):audible[-1]+1100]
 if len(x)>(b-t)*sr:
  x=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-f','f32le','-ar','48000','-ac','1','-i','-','-af','atempo='+str(len(x)/((b-t-.045)*sr)),'-f','f32le','-'],input=x.astype('f').tobytes()),'f')
 for j in range(0,len(x),4000):lip[int(t*12)+j//4000]=min(.98,np.std(x[j:j+4000])/(x.std()+.001)*.66)
 place(t,np.tanh(x*.15/(x.std()+.001)),1,.2 if sid==3 else -.2,.13)
lip.tofile(Path(os.environ["D"])/"speech")
for ch in range(2):
 x=clock(1.0)
 ir=noise(1,120,4280)*np.exp(-x*7.2);ir[:1260]=0
 reflections[:,ch]=fftconvolve(reflections[:,ch],ir/np.linalg.norm(ir))[:N]
 room[:,ch]=fftconvolve(room[:,ch],ir/np.linalg.norm(ir))[:N]
start=round(sr*offset)
mix=np.tanh((dry+room)[start:]*1.41)*.77
mix[:720]*=np.linspace(0,1,720)[:,None]
bed=np.tanh((bed+reflections)[start:]*1.41)*.77
bed[:720]*=np.linspace(0,1,720)[:,None]
bed[-5100:]*=np.linspace(1,0,5100)[:,None]
subprocess.run(['ffmpeg','-y','-v','error','-f','f32le','-ar','48000','-ac','2','-i','-','-c:a','aac','-b:a','160k','bed.m4a'],input=bed.astype('f').tobytes(),check=True)
mix[-5100:]*=np.linspace(1,0,5100)[:,None]
wavfile.write(Path(os.environ['D'])/'mix.wav',sr,(mix*32767).astype('int16'))
