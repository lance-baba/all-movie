"""Measure downstream coverage at the middle of actual free edges, in model space."""
import json,sys,subprocess,tempfile
from pathlib import Path
import numpy as np
from audit import read

def dot(a,b):
    return (a*b).sum(-1)

def probe(folder):
    _,q=read(folder/'net.bin')
    idx,u,w,_=np.fromfile(folder/'bindings.bin','<f4').reshape(-1,4).T
    panels=q[idx.astype(int)]
    row=panels[:,0]//38+w
    end=np.flatnonzero(np.diff(row)<-100)+1
    if len(end)<48:raise ValueError('missing longitudinal lanes')
    # Use all primary neighbors, including skipped planting sites, before the tail.
    i=np.flatnonzero((row[:-1]<125)&(np.diff(row)>0)&(np.arange(len(row)-1)<end[47]-1))
    assert np.all(panels[i+1,4]==0)
    plates=np.fromfile(folder/'plates.bin','<f4').reshape(len(row),16,3).astype(float)
    tip=plates[i,13]
    down=-plates[i,15]
    depth=np.full(len(i),np.inf)
    for start in range(0,12,3):
        for z in (0,1):
            k=start+z
            for tri in [[k,k+1,k+4],[k+4,k+3,k]]:
                a,b,c=plates[i+1][:,tri].transpose(1,0,2)
                e1=b-a
                e2=c-a
                p=np.cross(down,e2)
                det=dot(e1,p)
                valid=np.abs(det)>1e-10
                inv=1/np.where(valid,det,1)
                d=tip-a
                h=np.cross(d,e1)
                u=dot(d,p)*inv
                v=dot(down,h)*inv
                t=dot(e2,h)*inv
                hit=valid&(u>=0)&(v>=0)&(u+v<=1)
                depth=np.where(hit,np.minimum(t,depth),depth)
    return dict(pairs=len(i),above=int(((depth>0)&np.isfinite(depth)).sum()),
                below=int((depth<=0).sum()),miss=int(np.isinf(depth).sum()))

def main(exe):
    rows={}
    with tempfile.TemporaryDirectory() as folder:
        for frame in [201,209,214,220,221,226,235,242,244]:
            subprocess.run([exe,str(frame),'2'],cwd=folder,check=True)
            rows[frame]=probe(Path(folder))
    print(json.dumps(rows,indent=2))
if __name__=='__main__':main(Path(sys.argv[1]).resolve())
