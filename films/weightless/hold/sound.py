"""Temporary score and captions for the story pass."""
import os
from pathlib import Path
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
from story import lines
b=Path(os.environ['D'])
sr=24000
rng=np.random.default_rng(747)
t=np.arange(60*sr)/sr
def noise(freq):
 return sosfilt(butter(2,freq,fs=sr,btype='bandpass',output='sos'),rng.normal(size=len(t)))
base=noise([100,750])*.035+noise([1700,5000])*.003
bed=base*np.interp(t,[0,15,19,22,24,28,33,37,40,42,45,48,49,50,53,60],[.2,.7,1,2,4,2,.5,1,4,.1,2,4,0,3,1,.25])
def note(a,n,g=.05,length=2):
 x=t[:int(length*sr)]
 f=440*2**((n-69)/12)
 y=sum(np.sin(x*6.28318*f*k)/k**2 for k in [1,2,3])
 s=int(sr*a);bed[s:s+len(x)]+=(y*g*np.exp(-4*x/length)*np.minimum(x*45,1))[:len(bed)-s]
for a,m,dt in [(2.5,[76,74,69,64],.34),(6,[62,69,76],.7),(9,[62,69,76],.7),(12,[74,73,69,64],.61),(15,[62,69,74,76,78,81],.62),(19,[38,39,38,39],1),(34.5,[62,69,76],.7),(49,[62,69,76,78,81],.4),(53,[74,73,69,64],.9),(57,[62,69,76,78,74],.55)]:
 for k,n in enumerate(m):note(a+k*dt,n,.082,2.47)
for a in [28,29.34,31,32,33,34,*np.arange(37,40,.47),*np.arange(43,48,.33)]:
 note(a,36,.09,.3);note(a+.145,34,.07,.23)
for a,d,f,g in [(23.45,2.8,[50,450],.76),(23.45,.38,[1200,7150],.22),(25.3,.6,[2400,8000],.13),(49,.18,[110,1600],.56),(52,2,[440,3500],.21)]:
 bed+=noise(f)*g*np.exp(-np.maximum(0,t-a)*4/d)*(t>a)
from story import actual
anchors=np.array([0,6,13,50,53,60])
bed=np.interp(np.interp(t,[actual(a) for a in anchors],anchors),t,bed)
voice=np.zeros_like(t)
def stamp(t):
 i=round(t*1000)
 return f'00:00:{i//1000:02},{i%1000:03}'
with (b/'sub.srt').open('w') as out:
 for i,(a,end,sid,line) in enumerate(lines):
  print(i+1,stamp(a)+' --> '+stamp(end),line,'',sep='\n',file=out)
  rate,s=wavfile.read(b/f'v{i}.wav')
  y=resample_poly(s.astype(float),sr,rate)
  assert len(y)/sr<end-a+.001
  start=int(a*sr)
  voice[start:start+len(y)]=np.tanh(y/np.std(y)*.25)
  bed*=np.interp(t,[a-.1,a,end,end+.15],[1,.43,.43,1])
wavfile.write(b/'mix.wav',sr,np.int16(31000*np.tanh(voice+bed*1.8)*np.minimum(1,(60-t)*2)))
