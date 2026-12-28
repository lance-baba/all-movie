import json,subprocess as sp,numpy as np
from pathlib import Path
d={}
for name in ('film.mp4','phone.mp4'):
 frames=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_frames','-show_entries','frame=best_effort_timestamp_time','-of','json',name]))['frames']
 t=np.array([float(f['best_effort_timestamp_time']) for f in frames])
 assert len(t)==480
 err=abs(t-np.arange(480)/24)
 assert err.max()<1.e-6
 d[name]=dict(frames=len(t),max_error_s=float(err.max()),frame_interval_min=float(np.min(np.diff(t))),frame_interval_max=float(np.max(np.diff(t))))
print(d)
Path('review/timestamps.json').write_text(json.dumps(d,indent=2)+'\n')
