"""Create mouth tracks and timed captions, including the two overlapping noises."""
from pathlib import Path
import numpy as np, subprocess, os, json
from scipy.io import wavfile
from scipy.signal import butter,sosfilt
from scipy.ndimage import gaussian_filter1d
B=Path(os.environ['B'])
rate=16000
def fmt(t):
    ms=round(t*1000)
    return '00:%02d:%02d,%03d'%(ms//60000,ms//1000%60,ms%1000)
lines=[a.split() for a in Path('script.tsv').read_text().splitlines()]+[['180','F','']]
bus=np.zeros((2,rate*180),dtype='float32')
captions=[];manifest=[]
for i,(a,w,line) in enumerate(lines[:-1]):
    r,y=wavfile.read('audio/%03d.wav'%i)
    assert r==rate and Path('audio/%03d.txt'%i).read_text()==line
    y=y.astype('float32')/32768
    voiced=np.nonzero(abs(y)>.014)[0]
    y=y[max(0,voiced[0]-590):voiced[-1]+1100]
    a=float(a)
    limit=float(lines[i+1][0])-.088-a
    speed=max(1,len(y)/(r*(limit-.035)))
    if speed>1.007:
        print(i,round(speed,3),line)
        assert speed<1.12
        ret=subprocess.run(['ffmpeg','-loglevel','error','-f','f32le','-ar',str(r),'-i','-','-af','atempo='+str(speed),'-f','f32le','-'],input=y.tobytes(),stdout=subprocess.PIPE,check=True)
        y=np.frombuffer(ret.stdout,'<f4')[:int(r*limit)]
    y=sosfilt(butter(2,90,fs=r,btype='highpass',output='sos'),y)
    y=np.tanh(y*(.148/np.sqrt(np.mean(y*y))))
    y[-160:]*=np.linspace(1,0,160)
    start=round(r*a)
    bus[int(w=='F'),start:start+len(y)]=y
    stop=a+min(limit,max(1.05,len(y)/r+.19))
    caps=line.rstrip('。')
    if 55<=i<=58:caps="〔录音〕"+caps
    captions.append((a,stop,caps))
    manifest.append(dict(id=i,role=w,start=a,last_sample=round(a+len(y)/r,4),end=round(stop,4),speech=line))
captions+= [(55.99,58.13,'〔录音〕呼噜声'),(63.64,65.87,'〔录音〕呼噜里多了阵嗡嗡声'),(69.87,71.24,'〔录音〕嘀、嘀'),(138.23,139.7,'嘀、嘀'),(147.54,149.83,'〔录音〕呼噜声和抽气声'),(150.14,151.56,'〔录音〕嘀、嘀')]
with open('zh.srt','w') as s:
    last=0
    for i,(a,e,line) in enumerate(sorted(captions)):
        assert a>=last and a<e,(a,last,line)
        if i:print(file=s)
        print(i+1,fmt(a)+' --> '+fmt(e),line,sep='\n',file=s)
        last=e
Path('review/dialog.json').write_text(json.dumps(manifest,indent=1,ensure_ascii=False)+'\n')
f=np.arange(2700)/15
v=np.array([np.sqrt(np.mean(bus[:,max(0,int(t*rate)-470):int(t*rate)+740]**2,axis=1)) for t in f])
g=np.clip(v*4.2,0,1)
np.c_[g,gaussian_filter1d(g,1.45,axis=0)].astype('<f4').tofile(B/'mouth')
wavfile.write(B/'voices.wav',rate,(bus.T*31000).astype('int16'))
