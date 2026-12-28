from pathlib import Path
import subprocess as sp
import numpy as np
import json
def pcm(f):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',str(f),'-vn','-ac','1','-ar','24000','-f','f32le','-']),dtype='<f4')[:480000].astype('f8')
high=pcm('film.mp4')
low=pcm('../cherry-beat/film.mp4')
assert high.shape==low.shape==(480000,)
total=np.corrcoef(high,low)[0,1]
regions=[]
for t in range(0,20,2):
 j=t*24000
 a=low[j:j+48000]
 b=high[j:j+48000]
 peak=int(max(range(-12,13),key=lambda k: (np.roll(b,k)*a).sum()))
 c=np.corrcoef(a,b)[0,1]
 regions.append((t,t+2,peak,float(c)))
assert total>.95 and max(abs(row[2]) for row in regions)<3
print('Matched decoded mix',total,regions)
Path('review/mixmatch.json').write_text(json.dumps(dict(rate=24000,mono=True,corr=total,bounds_samples=12,columns=['start','end','lag_samples','r'],regions=regions),indent=2)+'\n')
