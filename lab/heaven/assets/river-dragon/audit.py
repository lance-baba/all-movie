if not __debug__:raise RuntimeError("audit requires assertions")
import numpy as np,sys
from pathlib import Path
def read(path):
    with path.open('rb') as f:
        nv,nf=np.fromfile(f,'<i4',2)
        p=np.fromfile(f,'<f4',nv*3).reshape(-1,3)
        q=np.fromfile(f,'<i4',nf*5).reshape(-1,5)
    return p,q
def inspect(p,q):
    f=q[:,:4]
    tri=np.vstack((f[:,[0,1,2]],f[f[:,2]!=f[:,3]][:,[2,3,0]]))
    ids,tri=np.unique(tri,return_inverse=True)
    tri=tri.reshape(-1,3)
    p=p[ids].astype(float)
    a,b,c=p[tri].transpose(1,0,2)
    n=np.cross(b-a,c-a)
    areas=np.linalg.norm(n,axis=1)
    n/=areas[:,None]
    edges=np.stack([tri,np.roll(tri,-1,axis=1)],axis=2).reshape(-1,2)
    order=np.argsort(edges.min(1)*len(p)+edges.max(1))
    e=edges[order]
    pair=np.flatnonzero((e[1:]==e[:-1,::-1]).all(1))
    dots=(n[order[pair]//3]*n[order[pair+1]//3]).sum(1)
    boundary=np.ones(len(e),bool)
    boundary[pair]=False
    boundary[pair+1]=False
    print('net',len(p),len(tri),boundary.sum(),'area',areas.min(),'min cosine',dots.min(),'folds',sum(dots<0))
    if (dots<0).any():
        print('fold samples',ids[tri[order[pair[dots<0]]//3]][:5])
    assert np.isfinite(p).all() and areas.min()>1e-8
    assert len(np.unique(np.sort(edges,axis=1),axis=0))==len(pair)+boundary.sum()
    assert boundary.sum()==76 and np.all((ids[e[boundary]]<38)|((ids[e[boundary]]>=259*38)&(ids[e[boundary]]<260*38)))
    assert len(p)-len(pair)-boundary.sum()+len(tri)==0
    graph=[[] for _ in p]
    for u,v in edges.tolist():
        graph[u].append(v)
        graph[v].append(u)
    seen={0}
    todo=[0]
    while todo:
        for v in graph[todo.pop()]:
            if v not in seen:
                seen.add(v)
                todo.append(v)
    assert len(seen)==len(p)
    return ids,tri,dots.min()
if __name__=='__main__':
    inspect(*read(Path(sys.argv[1])))
