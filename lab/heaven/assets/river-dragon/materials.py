"""Export the baked optical inputs and prove their pose invariance."""
import hashlib, json, subprocess, sys, tempfile
from pathlib import Path
import numpy as np

def save(exe,dest):
    baseline=None
    dest.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        for frame in range(201,245):
            subprocess.run([exe,str(frame),'3'],check=True,cwd=tmp)
            coat=np.fromfile(Path(tmp)/'coat.bin','<f4').reshape(-1,5)
            roots=np.fromfile(Path(tmp)/'bindings.bin','<f4').reshape(-1,4)
            axis=coat[:,2:]
            if len(coat)!=len(roots) or not np.isfinite(coat).all() or not np.allclose(np.linalg.norm(axis,axis=1),1,atol=2e-5):
                raise ValueError('missing binding or invalid tangent')
            fixed=np.column_stack([roots,coat[:,:2]])
            if baseline is None:baseline=fixed
            if not np.array_equal(fixed,baseline):
                raise ValueError(f'optical drift at {frame}')
            if frame==235:
                np.save(dest/'coat-235.npy',np.column_stack([fixed,axis]),allow_pickle=False)
    print(json.dumps(dict(plates=len(baseline),frames=44,
        columns=['panel','u','w','minimum spacing','base roughness','patch','tangent X','tangent Y','tangent Z'],
        roughness_p0_p50_p100=np.percentile(baseline[:,4],[0,50,100]).tolist(),
        fixed_sha256=hashlib.sha256(baseline.tobytes()).hexdigest()),indent=2))
if __name__=='__main__':save(Path(sys.argv[1]).resolve(),Path(sys.argv[2]))
