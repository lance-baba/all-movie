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
from pathlib import Path
from scipy.signal import resample_poly
out=Path(sys.argv[1])
radio={1,2,21,29,33,34,35}
for a,b,g in [(0,11.7,.033),(11.2,19,.026),(18.6,33.7,.017),(35.4,45,.01),(44.4,58.9,.028),(58.5,68.9,.024),(68.5,77.3,.035),(77,92.9,.016),(92.4,125.22,.044),(128.9,151.4,.017),(151.1,158.7,.014),(158.2,179,.007)]:
 beds(a,b,g,[(61,239,.8),(325,1561,.37),(2048,6800,.18)])
 if g>.02:drops(a,b,int(19*(b-a)),g*1.22)
for a in [1.3,8.44,11.25,25.12,44.5,57.55,60.1,71.7,74.4,86.1,93.26,99.8,109.1,113.35,118.1,121.6,129.6,136.4,144.4,154]:
 swell(a,3.35,79,705,.052,rng.uniform(-.65,.65))
 swell(a+.5,2.6,460,4310,.023,rng.uniform(-.72,.72))
for a in [.035,1.25,2.625]:
 x=clock(3.6);y=np.zeros_like(x)
 for f,g,k in [(351,.34,1.3),(714,1,1.68),(720,.46,1.97),(927,.53,2.3),(1510,.38,2.75),(2198,.27,4.3),(3761,.26,7.4)]:
  y+=g*np.sin(2*pi*f*x)*np.exp(-k*x)
 place(a,y*np.minimum(x*700,1),.145,-.24,.57)
 swell(a,.092,370,5000,.12,-.26,.02,.95)
for a,d in [(135.83,1.03),(137.5,1.05),(139.23,1.66)]:
 x=clock(d);env=np.minimum(1,np.minimum(x/.147,(d-x)/.3))
 y=np.zeros_like(x)
 for f,g in [(149,.8),(187.8,1.),(224,.51),(299,.48),(376,.23),(448,.13),(565,.11)]:
  y+=g*np.sin(2*pi*f*(x+.0025*np.exp(-x*11))+.072*np.sin(x*24))
 for delay,g in [(0,.159),(.242,.04),(.578,.022)]:
  place(a+delay,np.tanh(y*.71)*env,g,.33-.93*delay,.57)
for a in [2.625,11.35,29,36.5,60.5,72.48,77,93,101,109.73,112.59,118.8,121.55,158.07]:
 hit(a,.32 if a in [2.625,60.5,112.59,118.8] else .185)
for a,d,m in [(0,10,33),(6,12,29),(15,12,38),(23,11,33),(34,11,41),(42,11,38),(49,11,34),(55,12,31),(61,11,29),(68,12,33),(77,11,34),(85,10,29),(91,11,33),(97,12,34),(104,10,36),(109,11,37),(115,10,38),(130,12,38),(140,12,41),(146,12,43),(153,12,41),(161,12,36),(169,11,41)]:
 bowed(a,d,m,.063 if 68<a<119 else .045)
for a,notes in [(11.47,[62,69,64]),(19,[53,60,65]),(29.2,[45,52]),(37.4,[65,69,67]),(42,[62,60]),(47,[57,62]),(51,[65,69,67]),(55.3,[64,60]),(61,[50,57]),(68.6,[53,52]),(89.8,[69,64]),(112.8,[62,69,76]),(130,[62,69,64]),(142,[53,60,65]),(148.1,[65,69,67]),(152.9,[64,60,62]),(158.1,[53,60,65]),(163.2,[69,67]),(166.54,[60,62]),(171,[65,69,67]),(175,[60,65])]:
 for j,m in enumerate(notes):note(a+1.34*j,m,.115,6)
for t in range(77,120):
 swell(t,.064,1120,4010,.056,.13,.05,.87)
 if t>88:hit(t,.087+(t-88)*.002)
 if t>103:hit(t+.5,.071)
for j in range(12):
 a=94.74+j*.344
 swell(a,.21,61,291,.204,(-1)**j*.31,.079,.79)
 swell(a,.26,561,4780,.087,(-1)**j*.31,.043,.76)
for t in [22.07,81.78,103.94,111.49,112.68,162.47,172.36]:buckle(t)
for t in [162.34,162.61]:swell(t,.129,96,380,.189,-.47,.04,.86)
for t in [29.18,32.59]:key(t,957,.51,.05,.17)
for t in [153.25,155.97]:
 x=clock(.98);place(t,np.sin(2*pi*x*(980-211*x+42*np.sin(5*x)))*np.sin(x*pi)**2,.026,-.47,.93)
x=clock(4.85);place(112.67,(np.sin(2*pi*x*100)+.32*np.sin(2*pi*x*200))*np.sin(pi*x/4.85),.071)
swell(117.6,7.32,93,421,.13,.11,.64,.32)
swell(119.56,5.15,290,4662,.088,-.28,.46,.42)
for i in radio:
 a=json.load(open('script.json'))[i][0]
 rate,w=wavfile.read(out/'speech'/f'{i}.wav')
 swell(a-.17,.195,344,6070,.059,.24,.09,.6)
 swell(a-.12,len(w)/rate+.23,460,7160,.034,.27,.04,.05)
for ch in [0,1]:
 x=clock(2.39);ir=noise(2.39,146,4370)*np.exp(-x*2.84);ir[:1570]=0
 dry[:,ch]+=fftconvolve(room[:,ch],ir/np.linalg.norm(ir))[:N]
speech=np.zeros(N,'f');gain=np.ones(N,'f');cues=[]
for i,(a,txt,_) in enumerate(json.load(open('script.json'))):
 rate,x=wavfile.read(out/'speech'/f'{i}.wav');x=x/32768.
 x=sosfilt(butter(2,[76,10200],fs=rate,btype='bandpass',output='sos'),x)
 if i in radio:x=sosfilt(butter(3,[330,3380],fs=rate,btype="bandpass",output="sos"),x)
 x=resample_poly(x,4,3)
 x=np.tanh(x*.182/x.std())
 x[:180]*=np.linspace(0,1,180);x[-390:]*=np.linspace(1,0,390)
 k=round(a*sr);j=k+len(x)
 assert not speech[k:j].any()
 speech[k:j]=x*(.91 if i in (40,42)else 1)
 gain[k:j]=.36
 r=min(k,round(.27*sr));gain[k-r:k]=np.minimum(gain[k-r:k],np.linspace(1,.36,r))
 gain[j:j+17600]=np.minimum(gain[j:j+17600],np.linspace(.36,1,17600))
 cues.append([a,round(j/sr,3),txt])
print('durations',len(cues),'min gap',min(b[0]-a[1]for a,b in zip(cues,cues[1:])))
Path('cues.json').write_text(json.dumps(cues,ensure_ascii=False,indent=1))
bed=np.tanh(dry*1.42)*gain[:,None]*.77
print('voice over bed (dB)',20*np.log10(speech.std()/bed.std()))
mix=np.tanh(bed+speech[:,None]*1.13)*.91
mix[-sr*2:]*=np.linspace(1,0,sr*2)[:,None]
wavfile.write(out/'mix.wav',sr,np.int16(mix*32767))
