"""Compare lower sole geometry in the original and revised flight poses."""
import json, os
from pathlib import Path
import numpy as np
root=Path(os.environ['D'])
results={}
for name in ('old','wind'):
    a=np.loadtxt(root/(name+'.csv'),skiprows=1,delimiter=',')
    assert a.shape==(120,6) and np.isfinite(a).all()
    results[name]=[]
    for side in (0,1):
        rows=a[a[:,1]==side]
        assert list(rows[:,0])==list(range(84,144))
        settled=rows[rows[:,0]>=87]
        gap=abs(settled[:,5]).max()*1000
        drift=np.linalg.norm(settled[:,[2,4]]-settled[0,[2,4]],axis=1).max()*1000
        results[name].append(dict(max_gap_mm=round(float(gap),4),max_drift_mm=round(float(drift),4)))
        if name=='wind':
            assert gap<.1 and drift<.1
            # First contact in the measured 19.0 s and later window.
            first=int(rows[abs(rows[:,5])<.0001,0].min())
            assert first==(84 if side==0 else 87)
            results[name][-1]['first_contact_in_window']=first
print(results)
(root/'contact.json').write_text(json.dumps(results,indent=2)+'\n')
