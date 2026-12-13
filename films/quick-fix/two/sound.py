"""Original foley and chamber score, fixed seed, no samples or external audio services."""
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=48000;N=23*sr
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
def tick(t,f,v,pan):
 x=clock(.112)
 place(t,(np.sin(x*2*pi*f)+.5*np.sin(x*2*pi*2.64*f)+.32*noise(.112,1000,5100))*np.exp(-57*x),v,pan)
def clink(t,pan):
 for f,v in [(1150,.073),(1720,.036),(2763,.052),(4220,.027)]:key(t,f,.35,v,pan)
 tick(t,524,.14,pan)
def ratchet(t,d,pan):
 x=clock(d)
 env=np.sin(pi*x/d)**.76
 a=2*pi*np.cumsum(29+env*73)/sr
 raw=(.066*noise(d,500,2450)+.042*noise(d,2300,7600))
 place(t,env*((.38+.6*(.5+.5*np.sin(a))**4)*raw+.051*np.sin(a*2.0)+.04*np.sin(a*3.01)),1,pan)
 tick(t+.01,1136,.063,pan)
 tick(t+d,744,.08,pan)
def snore(t,d,v):
 x=clock(d)
 amp=np.sin(pi*x/d)**1.12
 a=2*pi*np.cumsum(82+21*amp+5*np.sin(x*20))/sr
 r=.46*np.sin(a)+.5*np.sin(2*a)+.39*np.sin(3*a)+.19*np.sin(4*a)
 y=.66*noise(d,160,550)+.26*noise(d,630,2200)+r
 place(t,amp*v*y*(.74+.26*np.cos(92*x+np.cos(x*25))),1,.31)
# Musical question, answer and victory. Keep the reveal free of dialogue.
swell(0,23,130,840,.006,.1,.02,.03)
for j in range(26):
 a=.065+j*.48
 if j%2==0:pluck(a,[40,47,45,47,40,47,43,45,47,43,45,47,40][j//2],.154,.63)
 else:
  for n in ([56,59,64] if j%8 in (1,3) else [57,61,64]):pluck(a,n,.053,.265)
  swell(a,.103,4600,9950,.013,.4,.04,.91)
for t,notes in [(.55,[71,76,78]),(2.79,[80,76,71]),(4.08,[73,69,66]),(8.08,[64,68,71,76]),(11.14,[71,76,80,83])]:
 for j,n in enumerate(notes):note(t+j*.227,n,.087,.45)
for n in [52,59,64,68,76]:note(12.48,n,.071,.69)
motor(.08,.283,393,.025)
gliss(.49,.18,298,497,.071,.35);gliss(.8,.23,390,692,.065,.36)
gliss(2.57,.23,305,528,.092,-.32);gliss(2.86,.19,418,261,.087,-.3)
swell(3.6,1.22,310,1700,.023,.5)
gliss(3.92,.47,618,203,.055,.39);thump(4.96,108,.194)
# Two contacts, eight quarter-phrases, physical seat then release
swell(5.05,.38,300,1490,.017,-.25)
clink(5.48,-.29);clink(9.04,.28)
for j in range(4):
 ratchet(5.51+.62*j,.49,-.26);ratchet(9.04+.395*j,.31,.26)
for a,p in [(7.86,-.2),(10.54,.23)]:
 thump(a,173,.237);clink(a,p);note(a+.11,88,.056,.46)
swell(8.17,.83,240,1750,.043,.06,.6,.35)
gliss(10.88,.39,204,562,.06,-.25)
gliss(11.67,.17,407,605,.077,-.11);gliss(11.91,.215,556,759,.069,-.09)
# Unbroken pullback, three diminishing wooden knocks
swell(13.08,3.04,120,860,.045,.05,.62,.35)
for i,at in enumerate([13.65,14.04,14.31,14.53,14.73,14.94,15.18,15.48]):
 thump(at,192-i*13,.115+i*.012)
 tick(at,812-i*70,.07,(-1)**i*.32)
gliss(15.37,.83,302,91,.082,-.3)
for j in range(3):
 a=15.94+j*1.47
 snore(a,.88,.057 if j==0 else .12)
 gliss(a+.91,.401,616,749,.031 if j==0 else .046,.29)
for a in [18.47,19.45]:thump(a,152,.117)
for a in [19.974,20.835]:
 thump(a,245,.262);tick(a,711,.114,.27);key(a,1090,.18,.082,.25)
gliss(20.19,.20,331,211,.058,-.23)
gliss(20.99,.171,297,423,.07,-.23)
gliss(21.26,.215,408,354,.071,-.23)
pip(21.57,1072);pip(21.725,1412)
motor(21.94,.46,346,.042)
for j,n in enumerate([52,59,64,76]):
 pluck(22.21+j*.107,n,.124,.52)
for ch in range(2):
 x=clock(3.82)
 ir=noise(3.82,135,3820)*np.exp(-x*4.8);ir[:1260]=0
 room[:,ch]=fftconvolve(room[:,ch],(ir/np.linalg.norm(ir)).astype('f'))[:N]
dry+=room
mix=np.tanh(1.93*dry)*.925
mix[-sr//8:]*=np.linspace(1,0,sr//8)[:,None]
wavfile.write(sys.argv[1],sr,(mix*32767).astype('int16'))
print('peak, rms',abs(mix).max(),np.sqrt((mix**2).mean()))
