import numpy as np, os
from pathlib import Path
from scipy.io import wavfile
from scipy.signal import sosfilt,butter
b=Path(os.environ['B'])
r=24000
vox=np.zeros(20*r)
for i,start in [(0,0),(1,38),(2,54),(3,88),(4,170),(5,187),(8,204)]:
 sr,x=wavfile.read('audio/%d.wav'%i)
 assert sr==r
 x=x.astype(float)
 a=start*2000
 vox[a:a+len(x)]=x*min(.85/abs(x).max(),.129/np.std(x))
envelope=np.sqrt(np.mean(vox.reshape(480,-1)**2,axis=1))
np.clip(np.convolve(envelope,[.16,.68,.16],mode='same')/.118,0,1).astype('<f4').tofile(b/'mouth')
out=np.zeros_like(vox)
rng=np.random.default_rng(2709)
def add(f,d,fn):
 a=round(f*2000)
 if a>=len(out):return
 t=np.arange(min(round(d*r),len(out)-a))/r
 out[a:a+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*660,0,1)
def noise(t,l,h):
 return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
def note(f,hz,d,v,rate):
 add(f,d,lambda t:v*np.exp(-rate*t)*(np.sin(6.283*hz*t)+.26*np.sin(12.598*hz*t)))
def hit(f,hz,lvl):
 add(f,.122,lambda t:np.exp(-t*53)*lvl*noise(t,540,6320))
 note(f,hz,.128,lvl*.58,45)
def brush(f,d,lvl):
 add(f,d,lambda t:lvl*noise(t,165,1740)*np.sin(np.pi*t/d)**2)
add(0,20,lambda t:.006*noise(t,120,2190))
brush(1,.55,.12)
for j in (4,5,6):
 add(j,.13,lambda t:np.sin((570-2010*t)*t*6.28)*np.sin(t*24)*.04)
for j in (9,10.5):
 hit(j,1880,.12 if j==9 else .047)
note(9,2868,.25,.047,15)
for j in [20,36,56,67,174,201]:brush(j,.32,.061)
for f in [82,106,120,130,140,149,158,170,230,237]:
 brush(f-3.2,.21,.074)
 hit(f,252,.22)
 hit(f+3.25,695,.093)
 if f in (170,230,237):continue
 hit(f+(4 if f==82 else 2.38),1681,.135);hit(f+(5 if f==82 else 3.5),1280,.052)
 brush(f+3.2,.365,.076)
 note(f+8,401,.14,.099,29)
 hit(f+8,718,.069)
 if f<120:note(f+8,1979,.26,.034,13)
for f,k in [(0,50),(6,57),(14,62),(21,57),(28,55),(35,50),(44,45),(52,50),(56,54),(63,57),(70,62),(94,62),(101,69),(111,66),(120,50),(125,57),(130,54),(135,57),(140,55),(144.5,62),(149,57),(153.5,61),(158,62),(162.5,69),(184,57),(191,55),(198,50),(205,55),(211,57),(218,61),(224,62),(230,69),(237,74)]:
 note(f,440*2**((k-69)/12),.56,.058 if f>=120 else .045,8)
 if 120<=f<165 or f>225:note(f,110*2**((k-69)/12),.34,.065,9)
out[-480:]*=np.linspace(1,0,480)
for name,x in [('effects',out),('mix',out+vox)]:
 wavfile.write(b/(name+'.wav'),r,np.clip(x,-1,1).astype('f'))
