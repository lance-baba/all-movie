"""Lightweight forward check across all hand goals, including off-camera motion."""
import os, subprocess as sp,json
from pathlib import Path
import numpy as np
b=Path(os.environ['B'])
table=b/'pose.log'
if not table.exists() or table.stat().st_mtime < (b/'film').stat().st_mtime or table.stat().st_size<1000:
    with table.open('w') as f:
        sp.run(['./film',*map(str,range(2700))],cwd=b,env=dict(os.environ,ONLY_HANDS='1',CONTACT='1'),stderr=f,check=True)
data=np.array([x.split()[1:] for x in table.read_text().splitlines() if x.startswith('IK')],float)
cuts=[a for a,_ in json.loads(Path('profile.json').read_text())['cuts']]
for id in (0,1):
 for side in (-1,1):
    x=data[(data[:,1]==id)&(data[:,2]==side)]
    print(id,side,'worst reaches',round(x[:,5].max(),3),'over .614m:',sum(x[:,5]>.614))
    q=x[x[:,5]>.614]
    if len(q):
        idx=np.where(np.diff(q[:,0])>1)[0]+1
        print([(round(y[0,0]/15,2), round(y[-1,0]/15,2),round(y[:,5].max(),2)) for y in np.split(q,idx)])
    d=np.linalg.norm(np.diff(x[:,6:9],axis=0),axis=1)
    d[np.isin(x[1:,0],cuts)|(np.diff(x[:,0])>1)]=0
    print('largest adjacent wrist changes',[(round(float(x[i,0]/15),2),round(float(d[i]),3)) for i in np.argsort(d)[::-1][:8]])
