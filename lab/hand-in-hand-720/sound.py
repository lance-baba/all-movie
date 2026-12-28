from pathlib import Path
import os,json
import numpy as np
from scipy.signal import butter,sosfilt
from scipy.io import wavfile
D=Path(os.environ['D'])
r=24000
text=['嘶，勒死我了。','老公，手给我。','给，这袋轻。','哎呀，都挂这儿。','哎，这下不勒了。','手给我。','真不用帮我拎。','我要这只！','咱走大路吧。','为啥呀？','远点儿。']
starts=[0,19,37,66,130,148,160,182,208,224,237]
ends=[18,35,52,84,147,158,176,196,222,236,254]
subs=list(zip(starts,ends,text))
Path('sub.json').write_text(json.dumps(subs[:-1]+[(244,255,text[-1])],ensure_ascii=False,indent=1))
n=22*r
voice=np.zeros(n);mouth=np.zeros(528)
for i,(a,b,line) in enumerate(subs):
 rate,x=wavfile.read(f'audio/{i}.wav')
 assert rate==r
 x=x.astype(float)/32768
 x=sosfilt(butter(2,78,fs=r,btype='highpass',output='sos'),x)
 x=x*.122/max(.015,x.std())
 x=np.tanh(x*1.32)*.78
 x[:130]*=np.linspace(0,1,130);x[-360:]*=np.linspace(1,0,360)
 start=a*2000;voice[start:start+len(x)]+=x
 for f in range(a*2,min(528,a*2+int(len(x)/1000)+1)):
  seg=x[max(0,(f-2*a)*1000-190):(f-2*a+1)*1000+140]
  mouth[f]=(-1 if i%2 else 1)*min(1,(seg.std()/.205)**.76)
np.convolve(mouth,[.13,.74,.13],mode="same").astype('<f4').tofile(D/'speech')
rng=np.random.default_rng(458)
fx=np.zeros(n)
def put(s,d,fn):
 t=np.arange(round(d*r))/r
 a=int(s*r)
 fx[a:a+len(t)]+=fn(t)*np.clip(np.minimum(t,d-t)*144,0,1)
def noise(t,l,h):return sosfilt(butter(2,[l,h],fs=r,btype='bandpass',output='sos'),rng.normal(size=len(t)))
put(0,22,lambda t:.008*noise(t,140,1530)*(.64+.26*np.sin(.95*t)))
for at in [1.45,4.62,5.04,10.8,11.57,16.4,20.89,21.18]:
 put(at,.176,lambda t:.009*np.sin(6.283*(3160*t-2600*t*t+5.2*np.sin(46*t)))*np.sin(np.pi*t/.176)**2)
for a,d in [(1,.42),(7,.37),(33,.51),(45,.45),(58,.39),(69,.33),(77,.6),(86,.51),(92,.46),(98,.69),(106,.44),(115,.31),(121,.68),(129,.49),(148,.38),(176,.65),(186,.23),(192,.42),(251,.56),(259,.25)]:
 put(a/12,d,lambda t:(.039 if a<144 else .013)*noise(t,420,4510)*(.57+.24*np.sin(t*52)+.16*np.cos(t*220))*np.sin(np.pi*t/d)**1.2)
for a,k in [(71,1790),(96,855),(110,695),(122,502),(189,380)]:
 put(a/12,.155,lambda t:(.057*np.sin(6.283*t*k)+.064*np.sin(6.283*t*k*1.94)+.18*noise(t,170,2700))*np.exp(-t*(32 if k<900 else 26)))
for a,f,amp in [(6,293,.012),(46,220,.026),(57,174,.024),(64,196,.028),(81,293,.021),(96,330,.038),(110,440,.043),(127,587,.039),(149,330,.027),(161,293,.018),(187,330,.043),(190,440,.038),(194,554,.028),(198,659,.026),(210,330,.017),(221,370,.022),(226,415,.023),(245,277,.024),(248,330,.029),(251,415,.036),(255,554,.039),(259,659,.026)]:
 d=min(.98,22-a/12)
 put(a/12,d,lambda t:amp*(np.sin(6.283*t*f)+.45*np.sin(6.283*t*f*2.004)+.13*np.sin(6.283*t*f*3.001))*np.exp(-t*4.5))
fx[-6000:]*=np.linspace(1,0,6000)
for k,v in [('mix',voice+fx),('foley',fx)]:
 wavfile.write(D/(k+'.wav'),r,(np.clip(v,-.99,.99)*32000).astype('int16'))
