"""Offline checks on the actual evaluated net for each frame, no frame rendering."""
from audit import inspect,read
from pathlib import Path
import numpy as np,subprocess,tempfile,sys,json,contextlib,io,hashlib

def sweep(exe):
    rows=[]
    with tempfile.TemporaryDirectory() as td:
        for frame in range(201,245):
            subprocess.run([exe,str(frame),'0'],cwd=td,check=True)
            p,q=read(Path(td)/'net.bin')
            with contextlib.redirect_stdout(io.StringIO()):
                ids,tri,worst=inspect(p,q)
            if not rows:
                base=q.copy()
            if not np.array_equal(q,base):raise ValueError('topology drift')
            rows.append((frame,float(worst)))
    print(json.dumps(dict(vertices=len(ids),triangles=len(tri),
        topology_sha256=hashlib.sha256(base.tobytes()).hexdigest(),
        max_adjacent_angle_deg={i:round(float(np.degrees(np.arccos(np.clip(k,-1,1)))),3) for i,k in rows}),indent=2))
    if min(k for _,k in rows)<=0:raise ValueError('adjacent faces turned past 90 degrees')
if __name__=='__main__':sweep(Path(sys.argv[1]).resolve())
