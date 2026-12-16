"""Track exact skin coordinates and nearest-root crowding, not scale intersections."""
from pathlib import Path
import hashlib, json, subprocess, sys, tempfile
import numpy as np
from scipy.spatial import cKDTree
from audit import read

def check(exe):
    baseline=None
    ratios={}
    with tempfile.TemporaryDirectory() as tmp:
        for f in range(201,245):
            subprocess.run([exe,str(f),'0'],cwd=tmp,check=True)
            raw=(Path(tmp)/'bindings.bin').read_bytes()
            if baseline is None:
                baseline=raw
            if raw!=baseline:
                raise ValueError('binding drift at '+str(f))
            p,q=read(Path(tmp)/'net.bin')
            idx,u,w,gap=np.frombuffer(raw,'<f4').reshape(-1,4).T
            assert len(idx)>0 and np.all((idx>=0)&(idx<len(q))&(idx==np.floor(idx)))
            assert np.all((u>=0)&(u<=1)&(w>=0)&(w<=1)&(gap>0))
            face=q[idx.astype(int)]
            assert np.all(face[:,2]!=face[:,3])
            weights=np.stack([(1-u)*(1-w),u*(1-w),u*w,(1-u)*w],axis=1)
            xyz=(p[face[:,:4]].astype(float)*weights[:,:,None]).sum(1)
            dist,nb=cKDTree(xyz).query(xyz,k=2)
            r=2*dist[:,1]/(gap+gap[nb[:,1]])
            if f==221:
                assert r.min()>.999
            ratios[f]=[round(float(v),5) for v in np.percentile(r,[0,1,50])]
    print(json.dumps(dict(roots=len(idx),panels_used=len(np.unique(idx)),
        sha256=hashlib.sha256(raw).hexdigest(),reference_frame=221,
        nearest_over_mean_gap_min_p01_median=ratios),indent=2))
if __name__=='__main__':check(Path(sys.argv[1]).resolve())
