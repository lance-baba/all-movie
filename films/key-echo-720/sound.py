import numpy as np, os
from scipy.io import wavfile
from scipy import signal
from pathlib import Path
R=48000
D=Path(os.environ['D'])
rng=np.random.default_rng(81)
bed=np.zeros((R*15,2))
def add(dst,s,x,pan=0):
 i=round(s*R);dst[i:i+len(x)]+=x[:,None]*np.sqrt([1-pan,1+pan])
def note(s,d,h,g,p=0):
 t=np.arange(round(R*d))/R
 add(bed,s,g*(np.sin(6.283185*h*t)+.21*np.sin(12.56637*h*t))*np.minimum(1,400*t)*np.exp(-t*3/d)*np.minimum(1,180*(d-t)),p)
def rub(s,d,h,g,p=0):
 t=np.arange(round(R*d))/R
 x=signal.sosfilt(signal.butter(2,[h*.26,h],fs=R,btype='band',output='sos'),rng.normal(size=len(t)))
 add(bed,s,g*x/x.std()*np.sin(np.pi*t/d)**2,p)
rub(0,15,700,.0018)
for s in [0,.67,1.33,1.89,2.36,10.65,11.01,11.46,11.92,12.28]:rub(s,.39,1950,.021)
note(2.25,.26,96,.138)
note(4.25,.075,740,.088)
for i,s in enumerate(np.arange(4.46,13,.8)):
 p=[-.44,-.51,-.18,.55,-.38,-.47,-.35,-.2,0,.05,.1][i]
 for k in [0,.146]:
  note(s+k,.21,2110,.078,p);note(s+k,.182,1582,.053,p)
for s,p in [(5.7,-.31),(6.2,.21),(6.53,.43),(7.06,.22),(7.56,-.25),(7.87,-.38)]:
 note(s,.15,97,.142,p);rub(s,.135,740,.045,p)
for s in [11.65,11.92,12.23,12.65,13.64]:
 for k in range(6):
  note(s+.023*k,.13,rng.uniform(2970,5280),.036)
  rub(s+.023*k,.044,8400,.016)
for moment in [10.02,10.34]:
 note(moment,.107,136,.107,-.32);rub(moment-.028,.116,1480,.033,-.32)
wavfile.write('bed.wav',R,(bed*32767).astype('int16'))
mix=bed.copy()
v=np.zeros(15*R)
for name,s in [('keys',.08),('ping',2.42),('check',7.38),('deny',9.12),('worth',13.38)]:
 rate,x=wavfile.read('audio/'+name+'.wav')
 x=signal.resample_poly(x.astype(float),R,rate)
 x=signal.sosfilt(signal.butter(2,93,fs=R,btype='highpass',output='sos'),x)
 x=.56*np.tanh(.23*x/x.std())
 v[round(s*R):round(s*R)+len(x)]=x
 add(mix,s,x)
 for dt,g in [(.034,.062),(.061,.037)]:add(mix,s+dt,x*g)
np.clip(np.std(v.reshape(360,-1),axis=1)*6.25,0,1).astype('f').tofile(D/'speech')
wavfile.write(D/'mix.wav',R,(np.clip(mix,-.92,.92)*32767).astype('int16'))
