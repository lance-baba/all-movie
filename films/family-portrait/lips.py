import numpy as np,os
from scipy.io.wavfile import read
a=np.zeros(624,dtype='<f4')
for i,t in enumerate([1.55,3.13,5.46,15.24]):
 r,s=read(f'v{i}.wav')
 for j in range(round(t*24),round((t+len(s)/r)*24)):
  p=max(0,int((j/24-t)*r))
  a[j]=min(1,np.mean(abs(s[p:p+r//24].astype(float)))/3700)
a.tofile(os.environ['D']+'/speech')
