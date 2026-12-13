"""Original foley and chamber score, fixed seed, no samples or external audio services."""
from build import out,root
import json,numpy as np,subprocess
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
sr=32000;N=192*sr
rng=np.random.default_rng(1845)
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
def knock(t,long=False,metal=False,pan=.1,amp=1):
 d=1.4 if long else .66;x=clock(d)
 f=147 if metal else 102
 y=np.zeros_like(x)
 for k,g,dec in [(1,.92,19),(1.82,.58,27),(3.83,.37,39),(6.48,.19,42),(10.7,.105,54)]:
  y+=np.sin(2*pi*f*k*x)*g*np.exp(-x*dec*(.33 if long else 1))
 y+=noise(d,480,4500)*np.exp(-x*163)*.54
 if metal:y+=.22*np.sin(2*pi*758*x)*np.exp(-x*(3.8 if long else 10))
 place(t,y*np.minimum(1,x*900),.56*amp,pan,.57)
def bass(t,v=.3):
 x=clock(3);place(t,np.sin(2*pi*(36*x+19*(1-np.exp(-5*x))))*np.exp(-x*2.1)*np.minimum(1,x*118),v)
def tick(t,p=.05,amp=1):
 x=clock(.18);place(t,(.62*np.sin(2*pi*1682*x)+noise(.18,1100,5700))*np.exp(-x*82)*np.minimum(1,x*2190),.083*amp,p,.37)
def chime(t):
 for j,n in enumerate([74,81,78,74,69,76]):key(t+j*.163,440*2**((n-69)/12),1.54,.102,.13)
# Platform draft, current through a ballast, cold pipe resonance and distant water.
for a,b in [(0,46.9),(47.1,82.1),(86.8,122),(120,145.5),(146.5,160.5),(162,192)]:
 for k in [-1,1]:
  swell(a,b-a,69,310,.018,k*.77,.08,.12)
  swell(a,b-a,340,1750,.005,k*.84,.1,.2)
for t,d in [(8,15),(20,11),(31,16),(47,18),(58,24),(88,32),(105,28),(119,26),(152,9),(162,13)]:
 x=clock(d)
 for f,v in [(48.999,.066),(73.416,.036),(97.998,.026),(146.83,.015)]:
  place(t,np.sin(x*2*pi*f+np.sin(x*1.7)*.47)*np.sin(pi*x/d)**2,v,rng.uniform(-.5,.5))
for t in [47,53,57,63,68,76,91,96,104,112,121,136,141,149,157]:
 swell(t,5,1600,5600,.007,.36)
for t in rng.uniform(48,145,65):
 if 77<t<92:continue
 x=clock(.23);place(t,np.sin(2*pi*(x*680+x*x*1823))*np.exp(-34*x),.024,rng.uniform(-.92,.91),.8)
# A three-note theme, increasingly incomplete as the door gets closer.
for t,n,d,v in [(4,62,5,.118),(6.1,69,6,.081),(8.3,65,9,.106),(14.6,57,6,.087),(18.3,60,7,.071),(21.8,62,8,.116),(32,74,6,.05),(36.9,50,9,.139),(39,61,8,.049),(50.1,45,8,.109),(55.4,62,7,.092),(58,69,6,.069),(62,65,9,.114),(65,53,7,.123),(68.3,60,8,.087),(72,61,5,.08),(88,74,6,.132),(90,69,8,.09),(93.3,65,7,.098),(97.9,46,7,.118),(109,48,8,.08),(115,55,5,.088),(117,62,6,.087),(122,63,5,.098),(130,50,5,.082),(140,53,6,.114),(144,48,3,.11),(157,62,6,.092),(162,69,6,.08),(165,66,6,.082),(169,57,7,.109),(171.2,62,5,.128),(182.1,50,9,.119),(184,62,7,.118),(185.7,69,6,.105),(187.3,66,5,.121),(188,74,4,.068)]:
 key(t,440*2**((n-69)/12),d,v,rng.uniform(-.38,.38))
for t,p in [(.18,-.08),(26,-.62),(77.61,.12),(105.51,.34),(112.13,-.45),(134.4,.4),(157.1,.05)]:
 for j,o in enumerate([0,.39,1.08]):knock(t+o,j==2,t>20,p,.86 if t>100 else 1)
knock(87.26,False,True,.035,1.25)
for t in [.19,.58,1.27]:
 for j in range(3):tick(t+.108+j*.066,.21,.9/(j+1))
for t in [1.3,8,26,37.21,47,71,87.26,97,101.46,130,139.3,147,156,164.87,180.6]:bass(t)
for t in np.linspace(0,1,47):
 tick(30.14+5.66*(.24*t+.76*(.5-.5*np.cos(t*pi))),.1,.83)
for t in [36.52,36.73,37,37.15,37.3,164.3,165.1,166.1,167.1,168.1]:tick(t,.3,1.3)
for t in [29.5,35,41,46.3,69,74,89.2,94,101,118,125,143,160,163]:
 swell(t,2.9,83,875,.038,.17)
for t in [42.23,42.67,43.08,43.47,43.86,44.21,44.61,45.04,45.43,45.86,46.21,46.56,47.32,48.1,48.91,49.8,50.55,51.3,52.3,73,74,75.13,76,77]:
 swell(t,.29,75,345,.063,.27 if int(t*2)%2 else -.28,.065,.85)
 swell(t,.21,1700,4300,.013,.1,.1,.72)
for t in [101.5,126.23,127.14,128.3,129.11,137.48,139.11,140.8,142.4,143.6]:
 d=.83;x=clock(d)
 place(t,(np.sin(2*pi*(x*311+x*x*121)+1.44*np.sin(x*33))+.51*np.sin(2*pi*638*x))*np.sin(x/d*pi)**3,.074,.28,.58)
 swell(t,.6,390,1800,.04,.08)
for t in np.arange(97.2,144,.74):
 if 104.5<t<115 or 134<t<137:continue
 x=clock(.33);place(t,np.sin(2*pi*59*x)*np.exp(-x*16)*np.minimum(1,x*100),.17)
for t in [130,131.38,132.76,136.82,138.2,139.58,140.96,142.34,143.72]:
 x=clock(.84);place(t,np.sin(x*2*pi*392+1.6*np.sin(2*pi*x*3.6))*np.sin(pi*x/.84)**1.8,.061,-.49)
for p in [-.66,.66]:
 swell(140,16,47,160,.103,p,.47,.18)
 swell(145.3,10.71,180,2300,.081,p,.22,.31)
 swell(148,8,2500,7600,.036,p,.28,.45)
for t in [176.45,178.4,180.35,182.3]:
 x=clock(.91);place(t,(np.sin(2*pi*136*x)+.48*np.sin(2*pi*272*x))*np.sin(x*pi/.91)**.67,.14,.15)
 chime(t)
tick(183.43);tick(187.7);tick(188.09);key(188.78,293.665,3,.096)
for i in range(2):
 x=clock(2.3);ir=noise(2.3,115,3700)*np.exp(-x*3.7);ir[:650]=0
 ir/=np.linalg.norm(ir)
 dry[:,i]+=fftconvolve(room[:,i],ir.astype('f'))[:N]
mix=np.tanh(dry*1.47)*.91
mix[-sr:]*=np.linspace(1,0,sr)[:,None]
out.mkdir(exist_ok=True,parents=True)
subprocess.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ar',str(sr),'-ac','2','-i','pipe:0','-codec:a','libmp3lame','-b:a','96k',str(out/'sound.mp3')],input=mix.astype('<f4').tobytes(),check=True)
print('rms',np.sqrt((mix*mix).mean()),'peak',np.abs(mix).max())
