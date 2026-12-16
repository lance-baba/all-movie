"""Negative controls on a production pose, using only the exported cage."""
import sys, tempfile, subprocess, contextlib, io
from pathlib import Path
import numpy as np
from audit import inspect,read

def test(exe):
    with tempfile.TemporaryDirectory() as td:
        subprocess.run([exe,'235','0'],cwd=td,check=True)
        p,q=read(Path(td)/'net.bin')
    ids,tri,dot=inspect(p,q)
    assert dot>0
    face=np.where(q[:,4]==1)[0][0]
    reversed_face=q.copy()
    reversed_face[face,:4]=q[face,:4][::-1]
    split=p.copy()
    split[q[face,0]]=np.nan
    for name,v,f in [('open shoulder',p,np.delete(q,face,0)),
                     ('duplicate panel',p,np.vstack((q,q[face]))),
                     ('winding',p,reversed_face),('invalid vertex',split,q)]:
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                inspect(v,f)
        except AssertionError:
            print('rejected',name)
        else:
            raise RuntimeError('bad net accepted: '+name)

if __name__=='__main__':test(Path(sys.argv[1]).resolve())
