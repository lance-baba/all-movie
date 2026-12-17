"""Estimate clearance of the extra 51 cranes against the photographed camera path."""
import numpy as np,sys
from pathlib import Path
def distances(log):
    paths=np.array([[float(x) for x in line.split(',')[1:5]] for line in log.splitlines() if line.startswith('path,')])
    if not np.array_equal(paths[:,0],np.arange(721)):raise ValueError('path')
    i=np.arange(51)
    g=i//17
    k=i%17-8
    q=paths[:,0,None]/24-22.8-2.29*g-.102*abs(k)
    pts=np.stack([41+(-1)**g*(q*18+k*3.9),347+g*11+8*np.sin(i*4.2)+q*4,-692-146*g-6*q+abs(k)*3],axis=2)
    d=np.linalg.norm(pts-paths[:,None,1:],axis=2)
    frame,bird=np.unravel_index(d.argmin(),d.shape)
    if d.min()<3:raise ValueError('crane near lens')
    return int(frame),int(bird),round(float(d.min()),2)
if __name__=='__main__':print(distances(Path(sys.argv[1]).read_text()))
