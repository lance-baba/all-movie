"""Compare the original running rig with the length constraint, in metres.
This is a geometry diagnostic, not approval of a performance or of a master."""
import json,math,os,subprocess
from pathlib import Path
import numpy as np
base=Path(os.environ['D'])
def bones():
    old=[]
    new=[]
    for i in range(36):
        for j in (-1,1):
            a=j*math.cos(math.tau*1.82*i/24)
            upper=np.array([j*.083,-.272+.086*abs(a),.102+.251*a])
            lower=np.array([j*.013,-.239+.198-.174*a,-.204+.159*a])
            old.append([np.linalg.norm(v) for v in (upper,lower)])
            new.append([np.linalg.norm(v/np.linalg.norm(v)*l) for v,l in zip((upper,lower),(.302,.269))])
    def spans(x):
        return np.round(np.array([np.min(x,0),np.max(x,0)]).T,4).tolist()
    return dict(original=spans(old), constrained=spans(new))
def analyse(tag):
    raw=subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',base/(tag+'.mp4'),'-vf','scale=480:240','-pix_fmt','gray','-f','rawvideo','-'])
    arr=np.frombuffer(raw,dtype='uint8').reshape((-1,240,480)).astype('f')
    assert len(arr)==36
    delta=np.abs(np.diff(arr,axis=0)).mean((1,2))
    assert min(delta)>0
    return dict(frames=len(arr),peak_change_at=int(delta.argmax()+1),mean_change=round(float(delta.mean()),3),peak_change=round(float(delta.max()),3))
print(json.dumps(dict(bone_ranges_metres=bones(),clips={tag:analyse(tag) for tag in ('run','lift','court')+(('valley',) if (base/'valley.mp4').exists() else ())}),indent=2))
