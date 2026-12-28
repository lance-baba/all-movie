"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=round(json.load(open("episode.json"))["seconds"]*sr)
rng=np.random.default_rng(337)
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
def mew(t,d):
 x=clock(d);u=x/d
 hz=np.interp(u,[0,.12,.25,.59,.8,1],[379,594,715,656,468,362])+11*np.sin(46*x)
 ph=2*pi*np.cumsum(hz)/sr
 y=sum(g*np.sin(j*ph) for j,g in enumerate([0,1,.52,.24,.17,.11,.04]))
 place(t,(y+.055*noise(d,930,4220))*np.sin(pi*u)**.79,.116,.17)
def peel(t):
 swell(t,.47,1700,7700,.039,-.18,.10,.32)
 rustle(t,.38,.065)
 x=clock(.38)
 phase=np.cumsum(55+306*np.sin(x*9)**2)*2*pi/sr
 place(t,np.sin(x/.38*pi)**.7*(.061*np.sin(phase*2.03)+.105*noise(.38,800,7500)*(.5+.5*np.sin(phase))**5),1)
 thump(t+.43,245,.112)
swell(0,24,110,1400,.005,-.3,.02,.03)
rustle(.02,.33,.039);thump(.04,116,.137)
for j in range(28):
 t=j*.5+.1
 if j%2==0:pluck(t,[45,52,50,52,45,49,50,52][j//2%8],.121,.52)
 else:
  for n in ([61,64,69] if j%4==1 else [62,66,71]):pluck(t,n,.053,.31)
  swell(t,.13,4800,10540,.008,.26,.05,.89)
for t,notes in [(.24,[73,76,78]),(2.59,[81,76,73,69]),(5.1,[69,73,76,81]),(7.42,[73,71,69]),(9.73,[71,74,78]),(12.11,[73,76,81,85])]:
 for j,n in enumerate(notes):note(t+.24*j,n,.086,.72)
thump(2.51,91,.174)
gliss(2.52,.421,275,127,.07,-.22)
swell(4.83,.39,180,1500,.029);peel(5.73)
thump(7.16,135,.168)
x=clock(4.3)
u=x/4.3
y=(.044*noise(4.3,730,4420)+.036*noise(4.3,140,466))*(.81+.19*np.sin(2*pi*1.7*(3*u*u-2*u**3)))
place(7.18,y*np.sin(pi*u)**.79,1)
rustle(7.88,3.16,.043)
for t in [8.44,9.65,10.41]:swell(t,.23,1500,5100,.027,.03,.64,.28)
for n in [57,64,69,73,81]:note(13.56,n,.079,.85)
mew(14.49,.806);swell(15.98,.24,820,2130,.014)
for t,n in [(16.83,69),(17.42,73),(18.23,76),(18.71,81),(19.35,80),(19.81,76),(20.39,73)]:
 note(t,n,.087,1.43);pluck(t,n-24,.061,.92)
rustle(18.24,.58,.039)
x=clock(3.23);u=x/3.23
y=(.43*noise(3.23,100,450)+.45*np.sin(2*pi*x*107)+.2*np.sin(2*pi*x*158))*(.67+.33*np.sin(2*pi*x*25.8))
place(18.26,y*np.sin(u*pi)**.66,.106,.3)
thump(21.5,77,.26);pluck(21.5,42,.18,.56)
peel(22.84);pluck(23.45,45,.13,.41)
for ch in range(2):
 x=clock(3.82)
 ir=noise(3.82,135,3820)*np.exp(-x*4.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
dry+=room
mix=np.tanh(1.93*dry)*.925
mix[-sr//8:]*=np.linspace(1,0,sr//8)[:,None]
# Keep the prelude separate from the story clock.
from opening import timing
_,offset=timing(json.load(open('episode.json')))
intro=np.zeros((round(offset*sr),2),np.float32)
for start,pitch,gain,pan in [(0,57,.165,-.22),(.18,64,.11,.16),(.36,73,.093,.04)]:
 i=round(start*len(intro)); x=np.arange(len(intro)-i)/sr
 ph=2*pi*440*2**((pitch-69)/12)*x
 tone=(np.sin(ph)+.48*np.sin(2.002*ph)+.14*np.sin(3.009*ph))*np.exp(-3.6*x)*np.minimum(1,x*165)
 intro[i:]+=gain*tone[:,None]*np.array([1-pan,1+pan])
intro*=np.minimum(1,np.arange(len(intro),0,-1)/(sr*.13))[:,None]
mix=np.concatenate([intro,mix])
wavfile.write(sys.argv[1],sr,(mix*32767).astype('int16'))
print('peak, rms',abs(mix).max(),np.sqrt((mix**2).mean()))
