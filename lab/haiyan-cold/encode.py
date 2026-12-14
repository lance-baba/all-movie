"""Encode a screened experimental take and check the decoded movie against both sources."""
from pathlib import Path
import json, sys, time, subprocess as sp, hashlib
import numpy as np
from audit import check, control, lab, load, green, sha, stats, psnr

def audio(p):
    return hashlib.sha256(sp.check_output(['ffmpeg','-v','error','-i',p,'-map','0:a',
        '-c','copy','-f','adts','-'])).hexdigest()
def decoded(p):
    with sp.Popen(['ffmpeg','-v','error','-xerror','-threads','1','-i',p,
                   '-an','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as pipe:
        for _ in range(72):
            yield np.frombuffer(pipe.stdout.read(1600*800*3),np.uint8).reshape(800,1600,3).astype(np.float32)
        check(not pipe.stdout.read(1) and not pipe.wait(),'bad decode')
def encode(frames,report,out):
    approved=lab/'haiyan-motion/action-takes/haiyan-ramp-v1/preview.mp4'
    check(sha(approved)==control['video'],'source audio')
    doc=json.loads(report.read_text())
    check(not doc['warnings'] and len(doc['frames'])==72,'internal hold')
    for i,item in enumerate(doc['frames']):
        check(i==item['frame'] and sha(frames/f'{i}.ppm')==item['sha'],'frame drift')
    dest=out/'cold.mp4'
    t=time.perf_counter()
    sp.run(['ffmpeg','-v','error','-n','-framerate','24','-i',frames/'%d.ppm','-i',approved,
            '-map','0:v','-map','1:a','-c:v','libx264','-crf','15','-pix_fmt','yuv420p',
            '-c:a','copy','-movflags','+faststart',dest],check=True)
    elapsed=time.perf_counter()-t
    v,a=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',dest]))['streams']
    check((v['codec_name'],v['width'],v['height'],v['pix_fmt'],v['avg_frame_rate'],int(v['nb_frames']),
           float(v['duration']))==('h264',1600,800,'yuv420p','24/1',72,3.0),'format')
    check(a['channels']==2 and a['codec_name']=='aac' and a['sample_rate']=='48000'
          and abs(float(a['duration'])-3)<.022 and audio(dest)==audio(approved),'audio')
    payload=dest.read_bytes()
    check(0<payload.index(b'moov')<payload.index(b'mdat'),'fast start')
    signals=[]; levels=[]; changes=[]; delivery=[]; same=[]; score=[]
    for i,(ref,test) in enumerate(zip(decoded(approved),decoded(dest),strict=True)):
        signals.append(green(test))
        levels.append(test.mean())
        if i:changes.append(np.abs(test-prev).mean())
        score.append(psnr(test-load(frames/f'{i}.ppm')))
        same.append(float(abs(test-ref).mean()))
        delivery.append(psnr(test-ref))
        prev=test
    check(np.min(signals[60:])>np.max(signals[:60]),'green')
    check(min(score)>32 and max(abs(np.diff(levels)))<1,'compression/brightness')
    check(min(changes)>.25 and max(changes)<3*np.median(changes),'duplicate or jump')
    result=dict(seconds=elapsed,mp4=sha(dest),bytes=len(payload),audioADTS=audio(dest),
                firstGreen=60,green=signals,levels=stats(levels),step=stats(changes),
                encodeDB=stats(score),pairedDB=stats(delivery),pairedMAE=stats(same),
                ranges='min/mean/max',reportSha=sha(report))
    print(json.dumps(result,indent=2))
if __name__=='__main__':
    encode(*map(Path,sys.argv[1:4]))
