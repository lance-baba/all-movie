from pathlib import Path
from scipy.io import wavfile
from scipy import signal
import numpy as np,os
b=Path(os.environ['B'])
R=24000
lines=[]
for i,l in enumerate(Path('script.tsv').read_text().splitlines()):
 s,who,text,tone=l.split('\t');s=float(s)
 hz,x=wavfile.read(f'audio/{i:02}.wav');assert hz==R
 x=signal.sosfilt(signal.butter(2,73,fs=R,btype='highpass',output='sos'),x.astype(float)/32768)
 x=x/max(np.percentile(abs(x),99.88),.003)
 lo,hi=np.where(abs(x)>.025)[0][[0,-1]]
 x=x[max(0,lo-1870):min(len(x),hi+2390)]
 x=np.tanh(x*.9)*.64
 x[:140]*=np.linspace(0,1,140);x[-140:]*=np.linspace(1,0,140)
 end=s+len(x)/R
 lines.append((i,s,end,who,text,x))
if __name__=='__main__':
 out=np.zeros((180*R,2));mouth=np.zeros((4320,4))
 for j,(i,s,e,who,text,x) in enumerate(lines):
  nextTime=lines[j+1][1] if j+1<len(lines) else 180
  if e+.13>nextTime:print(i,s,e,nextTime,text)
  a=round(s*R);l=min(len(x),len(out)-a);out[a:a+l,int(who=='W')]+=x[:l]
 for j in (0,1):
  x=out[:,j];p=(x.reshape(4320,-1)**2).mean(axis=1)**.5
  mouth[:,j]=np.clip(np.convolve(p,[.23,.61,.16],'same')*6.85,0,1)
  mouth[:,2+j]=np.clip(np.convolve(p,np.hanning(13)/6,'same')*9,0,1)
 mouth.astype('<f4').tofile(b/'mouth')
 wavfile.write(b/'speech.wav',R,(np.clip(out.sum(axis=1),-.99,.99)*32767).astype('int16'))
