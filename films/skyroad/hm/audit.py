"""Check decoded clips and actual head-local positions, before camera and neck transforms."""
import json, os, subprocess
from pathlib import Path
import numpy as np

root = Path(os.environ['D'])
report = {}
for age in (0, 1):
    clip = root / f'person{age}.mp4'
    decoded = subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',str(clip),
                                       '-f','framemd5','-'], text=True)
    hashes = [s.split(',')[-1] for s in decoded.splitlines() if not s.startswith('#')]
    assert len(hashes) == 72 and len(set(hashes)) > 60
    p = np.fromfile(root/f'{age}.bin','<f').reshape(72,17165,3)*1000
    assert np.isfinite(p).all()
    if age == 0:
        young = p.copy()
    else:
        assert np.max(abs((p-p[0])-(young-young[0]))) < .001
        report['neutral_shape_rms_mm'] = round(float(np.sqrt(np.mean(np.sum((p[0]-young[0])**2,axis=1)))),3)
    x,y,z = young[0].T
    x = abs(x)
    stats = {'frames':len(hashes),'distinct':len(set(hashes))}
    for name, frame, mask in [
        ('blink',29,(abs(x-30)<11)&(abs(y)<6)&(z<-87)),
        ('brow',18,(abs(x-30)<14)&(abs(y-17)<6)&(z<-80)),
        ('corner',65,(abs(x-21)<4)&(abs(y+76)<5)&(z<-94)),
        ('cheek',65,(abs(x-41)<9)&(abs(y+42)<11)&(z<-72))]:
        dist = np.linalg.norm(p[frame,mask]-p[0,mask],axis=1)
        stats[name+'_peak_mm'] = round(float(dist.max()),3)
        assert dist.max() > .01
    report[['young','old'][age]] = stats
print(json.dumps(report,indent=2))
(root/'metrics.json').write_text(json.dumps(report,indent=2)+'\n')
