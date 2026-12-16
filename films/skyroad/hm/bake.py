"""Subdivide neutral positions and expression deltas with the same linear stencil."""
from pathlib import Path
import numpy as np
import os,sys
def refine(p,f):
 n=len(p)
 a=f.ravel();b=np.roll(f,-1,axis=1).ravel()
 edges,e,count=np.unique(np.sort(np.stack((a,b),1),1),axis=0,return_counts=True,return_inverse=True)
 e=e.ravel()
 center=p[f].mean(1)
 mid=p[edges].mean(1)
 new=mid*.5
 np.add.at(new,e,np.repeat(center,4,axis=0)*.25)
 new[count==1]=mid[count==1]
 degree=np.bincount(a,minlength=n)[:,None]
 buf=np.zeros_like(p)
 np.add.at(buf,a,np.repeat(center,4,axis=0)+2*mid[e])
 updated=((degree-3)*p+buf/degree)/degree
 updated[np.unique(edges[count==1])]=p[np.unique(edges[count==1])]
 faces=np.stack((a,n+e,np.repeat(np.arange(len(f)),4)+n+len(edges),n+np.roll(e.reshape(-1,4),1,axis=1).ravel()),axis=1)
 return np.concatenate((updated,new,center)),faces
raw=np.load(Path(__file__).with_name('hm08.npz'),allow_pickle=False)
keys='young old closure wide slit lift inner down smile jaw press'.split()
p=np.hstack([raw[k] for k in keys]).astype('d')
f=raw['faces']
assert p.shape==(4305,33) and f.shape==(4278,4)
p,f=refine(p,f)
assert np.isfinite(p).all() and f.min()==0 and f.max()==len(p)-1
print(p.shape,f.shape)
with open(Path(os.environ['D'])/'head.bin','wb') as out:
 np.array([len(p),len(f)],'<i4').tofile(out)
 p.astype('<f4').tofile(out);f.astype('<i4').tofile(out)
