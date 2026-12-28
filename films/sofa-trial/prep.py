from pathlib import Path
import numpy as np,os,json,hashlib
from scipy.io import wavfile
from scipy.ndimage import gaussian_filter1d
d=Path(os.environ['D']);b=Path(os.environ['B'])
r=json.loads(Path('../../lab/sofa60/review/render.json').read_text())
def check(p,h):assert hashlib.sha256(p.read_bytes()).hexdigest()==h,p
for k,i in [('sunroom','3'),('lift','5')]:
    v=d/i/'volume.bin';check(v,r['sets'][k]['volume.bin'])
    (b/(k+'.bin')).write_bytes(v.read_bytes())
check(d/'tracer.h',r['tracer'])
s=np.zeros((720,3))
for i,ln in enumerate(Path('minute/lines.tsv').read_text().splitlines()):
    start,who,w=ln.split('\t')
    sr,x=wavfile.read(f'minute/voice/{i:02d}.wav')
    x=x.astype('f')/32768
    for f in range(720):
        t=round((f/12-float(start)+.033)*sr)
        if 0<=t<len(x):
            m=np.sqrt(np.mean(x[max(0,t-585):t+585]**2))
            s[f,{'小周':0,'妻子':1,'邻居':2}[who]]=min(1,m*6.3)
np.column_stack([s,gaussian_filter1d(s,1.03,axis=0)]).astype('<f4').tofile(b/'mouth')
