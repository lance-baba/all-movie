import numpy as np,os,json
from pathlib import Path
from scipy.io import wavfile
from scipy import signal
os.chdir(Path(__file__).resolve().parent)
lines=json.load(open('vo.json'));sr=24000
env=np.zeros([2,188*24]);audio=np.zeros(188*sr)
for j,(a,who,words,duration) in enumerate(lines):
 rate,x=wavfile.read(f'voices/{j}.wav');x=x.astype(float)/32768
 factor=1.15 if who=='父' else .991
 if False:factor*=1.08
 duration=min(duration*factor,(lines[j+1][0] if j+1<len(lines) else 187)-a-.34)
 x=signal.resample(x,round(duration*sr))
 x=signal.sosfilt(signal.butter(2,[87,7300],fs=sr,btype='bandpass',output='sos'),x)
 x=np.tanh(x*.17/x.std())*.98
 x[:85]*=np.linspace(0,1,85);x[-239:]*=np.linspace(1,0,239)
 idx=round(a*sr);end=idx+len(x)
 for k in range(idx//1000,end//1000):
  env[int(who=='满'),k]=min(1,np.std(x[max(0,k*1000-idx):(k+1)*1000-idx])*4)
 lines[j][-1]=round(a+duration,3)
 if who=="父":
  x=signal.sosfilt(signal.butter(2,[235,3550],fs=sr,btype='bandpass',output='sos'),x)*1.13
 audio[idx:end]+=x
wavfile.write('speech.wav',sr,(np.clip(audio,-1,1)*32500).astype(np.int16))
json.dump({'lines':lines,'env':[np.convolve(e,[.17,.64,.19],'same').round(3).tolist() for e in env]},open('timing.json','w'),ensure_ascii=False)
