import subprocess as sp,json
import numpy as np
def review(path,n,shot):
    info=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_streams','-of','json',path]))['streams'][0]
    if int(info['nb_frames'])!=n or info['avg_frame_rate']!='24/1' or info['width']!=1280 or info['height']!=640:raise ValueError('format')
    raw=sp.check_output(['ffmpeg','-v','error','-xerror','-i',path,'-vf','scale=320:160','-pix_fmt','gray','-f','rawvideo','-'])
    a=np.frombuffer(raw,np.uint8).reshape(n,160,320).astype(np.float32)
    step=np.abs(np.diff(a,axis=0)).mean((1,2))
    drift=np.abs(np.diff(a.mean((1,2))))
    flash=np.where(drift>6)[0].tolist()
    state=dict(min=float(step.min()),median=float(np.median(step)),max=float(step.max()),flash=flash)
    return state,issues_for(state,shot)

def issues_for(state,shot):
    issues=[]
    if state['min']<.06:issues.append('freeze')
    expected=[13,22,39,48] if shot==2 else []
    if state['flash']!=expected:issues.append('exposure')
    if shot!=2 and state['max']>max(3,state['median']*4):issues.append('jump')
    return issues
