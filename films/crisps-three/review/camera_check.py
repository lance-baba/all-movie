"""Checks that give useful timing feedback before the final encode."""
import numpy as np, os
from pathlib import Path
b=Path(os.environ['B'])
lines=b.joinpath(os.environ.get('TRACE','full.log')).read_text().splitlines()
frames=[r.split() for r in lines if r.startswith('ROUTE ')]
lens=np.array([r.split()[1:] for r in lines if r.startswith('LENS ')],float)
print('rendered',len(lens),'seconds',round(len(lens)/15,1),'shots',len({f[3] for f in frames}),'obstructions',sum(int(f[-1]) for f in frames))
print('largest movements in frame')
slow=[]
for s in sorted({int(f[3]) for f in frames}):
    z=lens[[i for i,f in enumerate(frames[:len(lens)]) if int(f[3])==s]]
    if len(z)<2:continue
    d=z[:,4:7]-z[:,1:4]
    d/=np.linalg.norm(d,axis=1)[:,None]
    ang=np.arccos(np.clip((d[1:]*d[:-1]).sum(axis=1),-1,1))*180/np.pi
    slow.append((round(ang.max(),3),int(z[ang.argmax(),0]),frames[s][4]))
print(sorted(slow,reverse=True)[:8])
