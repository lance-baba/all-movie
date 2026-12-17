"""Check the encoded pilot and every anchor before exporting a review copy."""
import sys,subprocess as sp,json,hashlib,shutil
from pathlib import Path
import numpy as np
from PIL import Image
from pilot import LOCK,FR,FRAMES,HERE,read,sha,check,trajectory,digest
from inspect_pass import inspect,sky_screen
def audit(cache,out):
    ev=inspect(cache)
    check(digest(ev)==LOCK,'study drift')
    sky_screen.decision(read(HERE/'internal.json'),ev)
    t=read(out/'trial.json')
    log=(out/'track.csv').read_text()
    check(trajectory(log)==ev['path'] and [int(l.split()[1]) for l in log.splitlines() if l.startswith('done ')]==list(FR),'route')
    m=out/'trial.mp4'
    check(t['screen']==LOCK and t['video']==sha(m) and list(t['rgb'])==list(map(str,FR)) and len(set(t['rgb'].values()))==len(FR),'trial')
    meta=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-show_frames','-show_entries','stream=width,height,codec_name,pix_fmt,avg_frame_rate:frame=pts_time','-of','json',m]))
    v,=meta['streams']
    check([v[k] for k in ('width','height','codec_name','pix_fmt','avg_frame_rate')]==[1600,900,'h264','yuv420p','24/1'],'format')
    pts=[float(r['pts_time']) for r in meta['frames']]
    check(len(pts)==len(FR) and max(abs(a-i/24) for i,a in enumerate(pts))<.00001,'cadence')
    anchors={}
    diffs=[]
    prev=None
    with sp.Popen(['ffmpeg','-v','error','-xerror','-i',m,'-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as p:
        for f in FR:
            im=Image.frombytes('RGB',(1600,900),p.stdout.read(4320000))
            if f in FRAMES:
                orig=Image.open(HERE/'stills'/f'{f}-hero.png')
                check(hashlib.sha256(orig.tobytes()).hexdigest()==ev['rgb'][f'{f}-hero']==t['rgb'][str(f)],'source drift')
                err=np.abs(np.asarray(im,float)-np.asarray(orig,float))
                anchors[f]=round(float(err.mean()),4)
                check(err.mean()<5,'compression')
            small=np.asarray(im.resize((320,180)),float)
            if prev is not None:diffs.append(round(float(np.abs(small-prev).mean()),4))
            prev=small
        check(not p.stdout.read() and p.wait()==0,'decode')
    check(min(diffs)>.2 and max(diffs)<30,'freeze or cut')
    result=dict(type='unreleased pilot',screen=LOCK,video=sha(m),frames=len(FR),fps=24,renderSeconds=t['seconds'],anchorMAE=anchors,stepMAE=diffs)
    (out/'metrics.json').write_text(json.dumps(result,indent=2))
    print(anchors,min(diffs),max(diffs),np.argmax(diffs)+166)
    dest=out/'cloud-bridge.mp4'
    check(not dest.exists(),'fresh review copy only')
    shutil.copyfile(m,dest)
    check(sha(dest)==t['video'],'copy')
if __name__=='__main__':audit(*map(Path,sys.argv[1:]))
