import numpy as np
from scipy.io import wavfile
from scipy import signal
r=48000
rng=np.random.default_rng(426)
bed=np.zeros(r*12)
def add(dst,s,x):
 i=round(s*r)
 dst[i:i+len(x)]+=x
def tone(s,d,h,g):
 t=np.arange(int(r*d))/r
 add(bed,s,g*(np.sin(6.283185*h*t)+.17*np.sin(12.56637*h*t))*np.minimum(1,600*t)*np.exp(-t*4/d)*np.minimum(1,100*(d-t)))
def rub(s,d,h,g):
 t=np.arange(int(r*d))/r
 x=signal.sosfilt(signal.butter(2,[h*.34,h],fs=r,btype='band',output='sos'),rng.normal(size=len(t)))
 add(bed,s,g*x/x.std()*np.sin(np.pi*t/d)**2)
rub(0,12,500,.001)
for t in [.02,.89,1.92,2.9,7.73,9.41]:rub(t,.55,2300,.013)
for t,f in [(4.12,620),(4.22,930),(5.49,980),(5.58,734)]:tone(t,.22,f,.056)
for s in [7.25,8.59,9.93]:
 for i,h in enumerate([988,1318,1661,1318]):
  tone(s+.118*i,.41,h,.102)
  tone(s+.118*i,.46,h/2,.04)
 for n in [0,.26]:
  tone(s+n,.23,136,.09);rub(s+n,.19,420,.018)
tone(11.17,.06,600,.074);rub(11.14,.064,3200,.033)
wavfile.write('bed.wav',r,(bed*32767).astype('int16'))
mix=bed.copy()
for s,name in [(0,'where'),(1.23,'sofa'),(3.66,'find'),(5.81,'ring'),(10.58,'oh')]:
 rate,x=wavfile.read('audio/'+name+'.wav')
 x=signal.resample_poly(x.astype(float),r,rate)
 x=signal.sosfilt(signal.butter(2,92,fs=r,btype='highpass',output='sos'),x)
 x=.115*x/np.std(x)
 x=.58*np.tanh(x/.58)
 add(mix,s,x)
 for dt,g in [(.034,.078),(.053,.04),(.076,.024)]:add(mix,s+dt,x*g)
wavfile.write('mix.wav',r,(np.clip(mix,-.92,.92)*32767).astype('int16'))
