"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
cfg=json.load(open("story.json"));sr=48000;N=round(cfg["duration"]*sr)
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
lines=cfg["lines"]
def cue(t):return t+cfg["intro"]
def bell(t,f,v=.08):
 for i,l in [(1.,1.),(2.01,.39),(2.74,.13)]:key(cue(t),f*i,.65,v*l,-.28)
def cat(t,v):
 x=clock(.74)
 f=np.interp(x,[0,.1,.255,.32,.62,.74],[505,751,805,831,519,394])+8*np.sin(x*56)
 ph=np.cumsum(2*pi*f/sr)
 y=np.sin(ph)+.65*np.sin(2*ph)+.27*np.sin(3*ph)+.18*np.sin(4*ph)
 place(cue(t),y*np.interp(x,[0,.11,.16,.35,.47,.74],[0,.17,.62,1,.49,0]),v,-.38)
# music
swell(0,26,178,1640,.0026)
for j,n in enumerate([62,66,69,74]):note(.06+j*.215,n,.074,1.16)
for j,t in enumerate([.06,1.43,2.92,4.32,5.75,7.21,8.67,10.1,12.48,13.94,15.37,16.88,18.55,19.94]):
 r=[50,47,43,45,50,42,43,50,47,43,45,50,43,50][j]
 if j>=8:
  note(cue(t),r,.055,1.7)
  note(cue(t+.28),r+19,.052,1.24)
 else:
  for i,n in enumerate([r,r+19,r+24,r+19]):pluck(cue(t+i*.29),n,.068 if i else .093,.39)
for a in [0.06,5.75,12.48,18.55]:
 for j,n in enumerate([81,78,74,76,78,71]):
  note(cue(a+j*.239),n,.024,.47)
# foley. t=0 is not the title.
rustle(cue(.34),.64,.024)
swell(cue(cfg['brush']-.03),.33,180,2950,.053,.2)
thump(cue(.83),138,.092)
gliss(cue(.94),.35,452,1111,.025,.16)
for j in range(6):pluck(cue(1.38+j*.104),[81,74,69,66,62,50][j],.059,.14)
rustle(cue(3.58),.37,.028)
swell(cue(5.44),.62,218,2000,.038,.4)
thump(cue(6.25),141,.078)
a,b=cfg['up']
rustle(cue(a+.42),1.45,.052)
for j in range(13):
 t=a+.51+j*.11
 thump(cue(t),123+j*6,.034)
swell(cue(8.89),.34,1233,7822,.027)
for i in range(3):bell(9.78+i*.17,880*2**(i/4),.036)
cat(11.71,.105)
for t in [12.17,12.44,12.76]:thump(cue(t),160,.07)
bell(12.64,1140)
cat(13.71,.07)
a,b=cfg['jump']
gliss(cue(a-.12),.34,184,520,.071,-.12)
swell(cue(a),.45,238,1474,.028)
thump(cue(b+.03),91,.168)
bell(b,988)
rustle(cue(b),.49,.042)
x=clock(1.96)
place(cue(b+.14),(.6*noise(1.96,95,320)+np.sin(x*2*pi*125))*(1+.52*np.sin(2*pi*x*25))*np.sin(pi*x/1.96),.035)
a,b=cfg['drop']
rustle(cue(a-.09),.43,.028)
bell(a+.05,1300,.043)
thump(cue(b),114,.18)
pluck(cue(21.98),38,.107,.78)
for j,n in enumerate([50,62,66,69,74]):
 pluck(cue(23.21+j*.122),n,.092,.42)
rustle(cue(23.38),.42,.044)
bell(23.85,1045,.067)
for ch in range(2):
 x=clock(1.3)
 ir=noise(1.3,135,3820)*np.exp(-x*6.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
bg=dry+room
duck=np.ones(N)
speech=np.zeros_like(dry)
for i,(a,b,s,txt) in enumerate(lines):
 rate,data=wavfile.read('v%d.wav'%i)
 x=data.astype(float)/32768
 ii=np.where(abs(x)>.009)[0]
 x=x[max(0,ii[0]-450):ii[-1]+575]
 x=resample_poly(x,3,1)
 if len(x)>(b-a)*sr:
  raw=subprocess.check_output(["ffmpeg","-v","error","-f","f32le","-ar","48000","-ac","1","-i","-","-af",f"atempo={len(x)/((b-a-.035)*sr)}","-f","f32le","-"],input=x.astype("f").tobytes())
  x=np.frombuffer(raw,"f")
 x=sosfilt(butter(2,88,fs=sr,btype='high',output='sos'),x)
 x*=min(2.6,.147/np.sqrt(np.mean(x*x)))
 x=np.tanh(x*1.17)
 k=int((cue(a)+.02)*sr);l=k+len(x)
 print(i,round(len(x)/sr,2),round(b-a,2))
 assert l<(cue(lines[i+1][0])-.01)*sr if i+1<len(lines) else l<N
 speech[k:l]=x[:,None]*([1,.93] if s==95 else [.92,1])
 duck[k:l]=.43
from scipy.ndimage import uniform_filter1d
duck=uniform_filter1d(duck,14000)
out=np.tanh(speech+bg*duck[:,None]*1.48)*.94
out[-6000:]*=np.linspace(1,0,6000)[:,None]
wavfile.write('mix.wav',sr,(out*32767).astype('int16'))
mouth=[]
for i in range(cfg["fps"]*cfg["duration"]):
 t=i/cfg['fps']-cfg['intro']
 male=any(a<=t<=b and s==95 for a,b,s,_ in lines)
 x=speech[round(i*sr/cfg["fps"]):round((i+1)*sr/cfg["fps"]),0]
 mouth.append(round(min(1.,float(np.sqrt(np.mean(x*x)))*4.6),3) if male else 0)
json.dump(mouth,open('mouth.json','w'))
