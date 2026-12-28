from pathlib import Path
import numpy as np,subprocess,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt
from scipy.ndimage import gaussian_filter1d
B=Path(os.environ['B'])
rate=16000
def fmt(t):
    return '00:%02d:%02d,%03d'%(int(t//60),int(t)%60,round(t*1000)%1000)
lines=[a.split() for a in Path('script.tsv').read_text().splitlines()]+[['540','F','']]
bus=np.zeros((2,rate*540),dtype='float32')
with open('zh.srt','w') as s:
    for i,(a,w,line) in enumerate(lines[:-1]):
        r,y=wavfile.read('audio/%03d.wav'%i)
        assert r==rate
        y=y.astype('float32')/32768
        voiced=np.nonzero(abs(y)>.014)[0]
        y=y[max(0,voiced[0]-650):voiced[-1]+1200]
        a=float(a)
        limit=float(lines[i+1][0])-.13-a
        speed=max(1,len(y)/(r*(limit-.02)))
        if speed>1.01:
            print(i,round(speed,2),line)
            ret=subprocess.run(['ffmpeg','-loglevel','error','-f','f32le','-ar',str(r),'-i','-','-af','atempo='+str(speed),'-f','f32le','-'],input=y.tobytes(),stdout=subprocess.PIPE,check=True)
            y=np.frombuffer(ret.stdout,'<f4')[:int(r*limit)]
        y=sosfilt(butter(2,90,fs=r,btype='highpass',output='sos'),y)
        y=np.tanh(y*(.145/np.sqrt(np.mean(y*y))))
        y[-160:]*=np.linspace(1,0,160)
        start=round(r*a)
        bus[w=='F' and 1 or 0,start:start+len(y)]=y
        if i:print(file=s)
        print(i+1,fmt(a)+' --> '+fmt(a+min(limit,max(1.02,len(y)/r+.28))),line.strip('。'),sep='\n',file=s)
f=np.arange(6480)/12
v=np.array([np.sqrt(np.mean(bus[:,max(0,int(t*rate)-450):int(t*rate)+740]**2,axis=1)) for t in f])
g=np.clip(v*4.15,0,1)
np.c_[g,gaussian_filter1d(g,1.82,axis=0)].astype('<f4').tofile(B/'mouth')
wavfile.write(B/'voices.wav',rate,(bus.T*31000).astype('int16'))
