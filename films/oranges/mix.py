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
# Short, weighted contacts; longer cloth swishes run underneath hand movement.
hit('handleSmallLeather2',.18,-21,.19,.72)
hit('cloth3',.94,-27,.16,1.04,169,5100)
hit('cloth2',4.83,-26,.17,.87,170,6300)
hit('dropLeather',5.97,-23,-.15,.78)
hit('bookClose',6.27,-13,-.12,.74,65,4700)
hit('metalClick',6.41,-14,.03,.93)
hit('metalLatch',6.49,-18,.05,1.17)
# Home two-bar chime. Striker tick and detuned resonances, off screen.
for start,hz,length,db in [(7.22,784,1.3,-16.8),(7.61,622.25,1.44,-17.5)]:
 u=time(length)
 x=sum(w*np.cos(2*np.pi*f*hz*u)*np.exp(-a*u) for f,w,a in [(1,1,3.3),(1.002,.43,3.7),(2.739,.39,12),(5.37,.12,22),(7.01,.07,34)])
 x+=bp(rng.normal(size=len(x)),400,4600)*np.exp(-u*148)*.45
 x=fade(x,.002,.1)
 add(fx,start,x*gain(db)/peak(x),-.42)
hit('footstep01',7.91,-30,-.2,.92,120,3800)
hit('doorOpen_1',8.115,-18,-.34,1.17,81,6500)
hit('footstep04',8.41,-29,.05,.94,105,4300)
hit('handleSmallLeather2',10.36,-26,.23,.8)
hit('bookFlip1',10.75,-23,.11,.72,170,7900)
hit('bookPlace2',10.855,-16,.04,.60,86,6200)
hit('bookPlace1',10.924,-23,-.1,.86,100,3700)
hit('bookPlace1',11.035,-28,.16,1.02,100,3500)
hit('cloth3',11.33,-28,.28,.87)
hit('cloth2',18.81,-23,.07,.86)
hit('bookPlace1',18.98,-24,.02,1.21,170,3600)
fx=room(fx,-19,.125)
# Low apartment ambience and change of perspective when the door opens.
for k in range(2):
 noise=rng.normal(size=N)
 u=np.arange(N)/sr
 air=bp(noise,132,1350)+bp(noise,1400,5200)*.13
 fx[:,k]+=air/air.std()*gain(-60)*(1+1.04*np.clip(np.minimum((u-8.1)*4,(10.16-u)*6),0,1))
music=channels()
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
chord(.025,[45,52,61,64],-26,1.25)
string(1.67,40,-32,.7)
chord(3.34,[47,57,62],-30,.84)
chord(5.20,[40,56,62,66],-26,1.04)
chord(6.57,[45,52,61,64],-25,.69)
for i,n in enumerate([42,49,57,61,64]):string(10.98+i*.163,n,-23-i*.8,.89,(-1)**i*.18)
chord(12.93,[38,54,59],-31,1.28)
# Leave the father's response exposed. Resolve after the carton enters frame.
string(17.98,40,-23,.68)
chord(18.29,[52,56,62],-26,.81)
chord(19.08,[45,52,61,64,69],-22,1.18)
music=room(music,-16,.18)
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
