"""Compare two raw 360-frame sequences, resetting temporal history on each cut."""
from pathlib import Path
import sys,json
import numpy as np
from PIL import Image
from scipy.ndimage import label

old,new,report = map(Path,sys.argv[1:])
film = Path(__file__).resolve().parents[2]/'films/key-echo-720'
starts = {a for a,b in json.loads((film/'profile.json').read_text())['cuts']}

def read(root,i):
    with Image.open(root/f'{i:03}.ppm') as im:
        if im.size != (720,1280) or im.mode!='RGB':
            raise ValueError(i)
        return np.asarray(im,dtype=np.int16)

def cluster(mask):
    y,x=np.nonzero(mask)
    if not len(y): return 0
    if len(y)>5000: raise ValueError('Large regression at frame '+str(i))
    labels,_=label(mask[y.min():y.max()+1,x.min():x.max()+1],np.ones((3,3)))
    return int(np.bincount(labels.ravel())[1:].max())

rows=[]
sse=0
for i in range(360):
    a=read(old,i)
    delta=read(new,i)-a
    # Per-pixel maximum absolute channel error. Squaring requires int32.
    error=np.abs(delta).max(axis=2)
    sse+=int(np.sum(np.square(delta,dtype=np.int32),dtype=np.int64))
    strong=error>=16
    row=dict(frame=i,changed=int(np.count_nonzero(error)),peak=int(error.max()),
             strong=int(strong.sum()),cluster=cluster(strong))
    if i not in starts:
        temporal=np.abs(delta-last_delta).max(axis=2)>=16
        still=np.all(a==last_image,axis=2)
        row.update(temporal=int(temporal.sum()),static_temporal=int((temporal&still).sum()),
                   temporal_cluster=cluster(temporal),repeat=int((strong&last_strong).sum()))
    rows.append(row)
    last_delta,last_image,last_strong=delta,a,strong
summary={}
for key in ('changed','peak','strong','cluster','temporal','static_temporal','temporal_cluster','repeat'):
    items=[r for r in rows if key in r]
    highest=max(items,key=lambda r:r[key])
    summary[key]=dict(total=sum(r[key] for r in items),max=highest[key],frame=highest['frame'])
summary.update(identical=sum(r['changed']==0 for r in rows),
               psnr_db=round(float(10*np.log10(255**2*360*720*1280*3/sse)),3) if sse else None)
print(json.dumps(summary,indent=2))
report.write_text(json.dumps(dict(summary=summary,frames=rows),indent=1)+'\n')
