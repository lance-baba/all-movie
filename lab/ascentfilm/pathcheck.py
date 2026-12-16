"""Check the complete 24 Hz route before committing the shade pass."""
from pathlib import Path
import numpy as np,sys
def inspect(file):
 rows=Path(file).read_text().splitlines()
 bad=[r for r in rows if r.startswith(('body ','danger '))]
 p=np.array([[float(x) for x in r.split()[1:]] for r in rows if r.startswith('path ')])
 a=np.degrees(np.arccos(np.clip((p[:-1,-3:]*p[1:,-3:]).sum(1),-1,1)))
 v=np.linalg.norm(np.diff(p[:,4:7],axis=0),axis=1)
 ranges=[float(x.split()[2]) for x in rows if x.startswith('dragon ')]
 print('samples',len(p),'max turn',a.max(),a.argmax(),'max step',v.max(),v.argmax(),'dragon',min(ranges),'near',bad[:10])
 if bad or len(p)!=960 or len(ranges)!=288 or min(ranges)<=10 or v.max()>=3.1 or a.max()>=2.5:raise ValueError('route')
if __name__=='__main__':inspect(sys.argv[1])
