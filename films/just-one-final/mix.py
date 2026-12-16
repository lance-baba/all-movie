"""Mandarin short, all cues use seconds from the delivered picture's first frame."""
import os,json,subprocess
from pathlib import Path
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfiltfilt,fftconvolve,resample_poly
from scipy.ndimage import uniform_filter1d,maximum_filter1d
sr=48000
cfg=json.load(open('profile.json'))
N=round(sr*cfg['frames']/cfg['fps'])
d=Path(os.environ['D'])
rng=np.random.default_rng(76091)
def channels():return np.zeros((N,2),float)
def time(dur):return np.arange(round(sr*dur))/sr
def gain(db):return 10**(db/20)
def bp(y,a=83,b=15600):return sosfiltfilt(butter(2,[a,b],btype='bandpass',fs=sr,output='sos'),y,axis=0)
def peak(x):return abs(x).max()+1e-9
def fade(x,attack=.003,release=.025):
 u=np.arange(len(x))
 return x*np.minimum(1,u/(attack*sr))*np.minimum(1,u[::-1]/(release*sr))
def add(track,t,x,pan=0):
 a=round(t*sr)
 if a<0:x=x[-a:];a=0
 n=min(N-a,len(x))
 track[a:a+n]+=x[:n,None]*np.sqrt([1-pan,1+pan])
def room(x,level,decay=.08):
 # sparse reflections with a fast, low-pass diffuse tail
 size=int(sr*.34)
 y=np.zeros_like(x)
 for k in range(2):
  h=rng.normal(size=size)*np.exp(-np.arange(size)/(sr*decay*.54))
  h[:round(.024*sr)]=0
  h/=np.linalg.norm(h)
  for delay,amp in [(9,.81),(16,.56),(23,.42),(31,.3)]:
   h[round((delay+rng.uniform(-2,2))*.001*sr)]=amp
  h=bp(h,178,6200)
  y[:,k]=fftconvolve(x[:,k],h)[:N]*gain(level)+x[:,k]
 return y
fx=channels()
def hit(name,t,db,pan=0,speed=1,lo=86,hi=13500):
 raw=subprocess.check_output(['ffmpeg','-v','error','-i','audio/foley/'+name+'.ogg','-ar',str(sr),'-ac','1','-f','f32le','-'])
 y=np.frombuffer(raw,'<f4')
 x=bp(resample_poly(y,100,round(100*speed)),lo,hi)
 add(fx,t-np.argmax(abs(x))/sr,fade(x)*gain(db)/peak(x),pan)
music=channels()
u=time(1.17)
wind=bp(rng.normal(size=len(u)),640,4200)
add(fx,.01,fade(wind,.077,.42)*.104)
add(fx,.05,fade(np.sin(6.283*(365*u-91*u*u+1.4*np.sin(17*u))),.09,.51)*.008)
hit('cloth2',1.36,-26)
hit('bookPlace2',1.93,-20,.25)
hit('cloth3',2.71,-22,.25)
hit('cloth2',3.51,-16,-.25,.75)
hit('metalLatch',3.98,-23,.4,1.4)
for at,dur,level in [(5.53,1.1,.14),(6.78,.49,.145),(7.44,.67,.16),(8.2,.35,.105),(8.69,.43,.085)]:
 u=time(dur)
 air=rng.normal(size=len(u))
 wind=(bp(air,515,4200)+bp(air,830,1270)*.8)*(.63+.11*np.sin(23*u)+.08*np.sin(41*u))
 add(fx,at,fade(wind,dur*.18,dur*.54)*level)
 if at<8:
  add(fx,at,fade(np.sin(6.283*((356-at*12)*u-39*u*u+1.4*np.sin(17*u))),.12,dur*.42)*.006)
hit('cloth2',8.18,-25)
hit('cloth3',10.06,-21,.15)
hit('bookPlace1',10.64,-23)
hit('handleSmallLeather2',11.58,-22)
def edit(t):
 return t if t<11 else 11+(t-11)/1.2 if t<=16.5 else t-46/24
for i,(at,end) in enumerate([(11.71,13.92),(14.14,15.26),(15.48,16.43)]):
 at,end=edit(at),edit(end)
 hit('metalClick',at,-19,0,1+i*.065)
 dly=end-at
 u=time(dly)
 rpm=(1-np.exp(-u*26))*(1-.34*np.maximum(0,(u-dly+.13)/.13))
 phase=np.cumsum(rpm*6.283*(189+i*8)/sr)
 whir=.33*np.sin(phase)+.17*np.sin(phase*2)+.08*np.sin(phase*5)+bp(rng.normal(size=len(u)),288,3150)
 add(fx,at,fade(whir,.073,.129)*.094)
 hit('metalClick',end,-23,0,.88)
for i,at in enumerate([17.96,18.13,18.3,18.49,19.06]):
 at=edit(at)
 u=time(.19)
 add(fx,at,fade(np.sin(6.283*(240+49*i)*(u-.97*u*u))*np.exp(-u*22))*.108)
hit('cloth3',edit(20.31),-22,.3)
hit('cloth2',edit(20.82),-19,-.15)
hit('bookPlace2',edit(21.12),-23)
fx=room(fx,-24)
# Fingerpicked acoustic motif, damped partials and a small body resonance.
def string(t,n,db,length=1,pan=0):
 f=440*2**((n-69)/12)
 u=time(length)
 x=u+.000069*(1-np.exp(-u*82))
 y=0
 for i in range(1,17):
  pluck=np.sin(i*.23*np.pi)*np.cos(i*.135*np.pi)
  detune=(1+.000054*i*i)**.5
  y+=pluck/(i**1.01)*np.sin(2*np.pi*i*f*x*detune)*np.exp(-u*(2.5+.74*i)/length)
 y+=rng.normal(size=len(x))*.048*np.exp(-u*69)
 y=fade(y,.004,.067)
 add(music,t,y*gain(db)/peak(y),pan)
def chord(t,notes,db,length):
 for j,n in enumerate(notes):string(t+.026*j,n,db-j*.6,length,(-1)**j*.24)
chord(.04,[45,52,61],-26,1)
for t,n in [(.54,64),(1.04,69),(1.48,73),(2.6,64),(2.86,61),(3.13,57),(5.41,42),(6.75,41),(7.45,40),(8.18,36),(10.63,52),(11.2,56),(11.71,59),(12.26,62),(12.8,64),(13.36,68),(14.14,69),(14.73,73),(15.48,76),(16,73),(17.49,81),(17.94,76),(18.3,73),(18.53,69),(20.57,46)]:
 string(edit(t),n,-21,.82)
for t in [11.71,14.14,15.48]:
 chord(edit(t),[45,52,61],-25,.76)
chord(edit(19.09),[45,52,61,64],-21,1.05)
chord(edit(22.56),[45,57,64,73],-20,.47)
music=room(music,-19)
# Keep actor performances intact. The dialogue stem drives both the lips and ducking.
actors=channels()
for take,start,stop,db,pan in json.load(open('takes.json')):
 hz,samples=wavfile.read(Path('audio')/(take+'.wav'))
 assert hz==24000 and samples.ndim==1
 y=resample_poly(samples.astype(float)/32768,2,1)
 assert start+len(y)/sr <= stop+.001,(take,len(y)/sr)
 y=bp(y,68 if take.startswith('dad') else 86,10800)
 y+=.13*bp(y,1600,4200)
 y=fade(y,.005,.026)
 # Gentle syllable leveling before the room. No change in speed or pitch.
 env=np.sqrt(np.maximum(1e-9,uniform_filter1d(y*y,round(sr*.077))))
 y*=np.clip((np.percentile(env,78)/env)**.32,.71,1.32)
 level=np.percentile(np.sqrt(np.maximum(1e-9,uniform_filter1d(y*y,round(sr*.08)))),77)
 y*=gain(db)/level
 print(take,start,round(start+len(y)/sr,3),round(20*np.log10(peak(y)),2))
 add(actors,start,y,pan)
mouth=np.zeros(624,'f')
for i,frame in enumerate(np.split(actors.mean(1),cfg['frames'])):
 mouth[i+cfg['source_in']]=np.clip((frame.std()-.006)*7.8,0,.98)
mouth.tofile(d/'speech')
envelope=maximum_filter1d(np.abs(actors).mean(1),size=round(sr*.21))
duck=uniform_filter1d(np.clip(envelope/.12,0,1),round(sr*.14))
bed=fx*(1-.33*duck[:,None])+music*(1-.43*duck[:,None])
actors=room(actors,-23,.089)
def finish(x,db):
 x=x*gain(db)
 # Stereo linked look-ahead gain limit with a short release.
 peaks=maximum_filter1d(np.max(abs(x),axis=1),size=round(.056*sr))
 reduction=uniform_filter1d(np.minimum(1,gain(-2)/np.maximum(peaks,1e-6)),round(sr*.046))
 x*=reduction[:,None]
 x[:400]*=np.linspace(0,1,400)[:,None]
 x[-4200:]*=np.linspace(1,0,4200)[:,None]
 return x
mix=finish(actors+bed,2.0)
subprocess.run(['ffmpeg','-y','-v','error','-f','f32le','-ar',str(sr),'-ac','2','-i','-','-c:a','aac','-b:a','160k','bed.m4a'],input=finish(bed,2.0).astype('f').tobytes(),check=True)
wavfile.write(d/'mix.wav',sr,(mix*32767).astype('int16'))

subprocess.run(['ffmpeg','-v','error','-y','-i',d/'mix.wav','-c:a','aac','-b:a','192k',d/'sound.m4a'],check=True)
