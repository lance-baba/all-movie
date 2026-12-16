"""Local diagnostics for the actor study, not an artistic acceptance test."""
import os,json,subprocess,hashlib
from pathlib import Path
import numpy as np
root=Path(os.environ["D"])
def decode(clip,frames):
    path=root/(clip+'.mp4')
    meta=json.loads(subprocess.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_streams','-of','json',path]))['streams'][0]
    if meta['avg_frame_rate']!='24/1':raise RuntimeError(clip)
    data=subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',path,'-vf','scale=400:200','-pix_fmt','gray','-f','rawvideo','-'])
    arr=np.frombuffer(data,np.uint8).reshape(-1,200,400)
    if len(arr)!=frames or len({hashlib.sha256(a).digest() for a in arr})!=frames:
        raise RuntimeError('wrong length or duplicate frames in '+clip)
    diff=np.abs(np.diff(arr.astype('f'),axis=0)).mean((1,2))
    return dict(frames=len(arr),rate=meta['avg_frame_rate'],largest_luma_change=round(float(diff.max()),4),peak_frame=int(diff.argmax()+1))
metrics=subprocess.check_output([root/'iris-check'],text=True).strip().splitlines()
clips={tag:decode(tag,72 if tag.startswith('angle') else 36) for tag in ['angle3','angle4','run','lift','court']}
print(json.dumps(dict(controls=metrics,clips=clips),indent=2))
