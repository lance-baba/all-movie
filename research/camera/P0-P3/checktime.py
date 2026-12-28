from pathlib import Path
import scipy.io.wavfile as w
import numpy as np
for k,n,s in [('fair-share-720',0,.53),('no-need-720',2,3.99)]:
 r,a=w.read('/workspace/motion/films/%s/audio/%s.wav'%(k,n));a=a.astype(float)
 print(k,r,len(a)/r,'thresholds',[(db,round(np.where(abs(a)>np.max(abs(a))*10**(db/20))[0][0]/r+s,4)) for db in (-35,-28,-20)])
