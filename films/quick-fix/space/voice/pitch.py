import numpy as np,glob
from scipy.io import wavfile
for f in sorted(glob.glob('sample*wav')):
 sr,x=wavfile.read(f);x=x.astype(float);ps=[]
 for j in range(0,len(x)-720,160):
  y=x[j:j+720];a=np.correlate(y,y,'full')[719:]
  i=np.argmax(a[47:221])+47
  if a[0]>1e9 and a[i]>.43*a[0]:ps.append(sr/i)
 print(f,np.round(np.percentile(ps,[10,50,90])))
