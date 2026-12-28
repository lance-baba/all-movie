import numpy as np
from scipy.io import wavfile
from scipy import signal
from pathlib import Path
import os
b=Path(os.environ["B"])
rate=24000
lines=[
 (0,.09,1.74,'就差这最后一颗了'),
 (1,2.14,3.5,'哎！别扒拉！'),
 (2,4.95,6.86,'完了，滚冰箱底下了'),
 (3,7.28,8.76,'拿尺子够一下'),
 (4,13.45,15.23,'哎呀，越捅越远'),
 (5,15.76,18.38,'工具箱里，那个带镜头的夹子呢？'),
 (6,22.81,25.51,'嚯！你在这儿开了个玩具店啊？'),
 (7,26.09,27.1,'看见了'),
 (8,27.64,29.58,'张开……夹！'),
 (9,36.84,38.82,'嘿，出来了！'),
 (10,40.2,41.14,'还来？'),
 (11,42.15,44.17,'这回，慢了一步吧？')]
def voice(i):
 hz,x=wavfile.read(f'audio/{i}.wav')
 assert hz==rate
 x=signal.sosfilt(signal.butter(2,83,fs=rate,btype='highpass',output='sos'),x.astype(float)/32768)
 x=x/max(np.percentile(np.abs(x),99.9),.001)
 return np.tanh(x*.88)*.66
if __name__=='__main__':
 a=np.zeros(45*rate)
 for i,s,e,_ in lines:
  v=voice(i)
  if i not in [3,5]:a[round(s*rate):round(s*rate)+len(v)]=v
 z=np.sqrt((a.reshape(1080,-1)**2).mean(axis=1))
 np.clip(np.convolve(z,[.26,.59,.15],'same')*6.8,0,1).astype('<f4').tofile(b/'mouth')
