"""Only produce a shareable study after checking the soundtrack and decoding every frame."""
from pathlib import Path
import sys,hashlib,json
import numpy as np
from PIL import Image
import subprocess as sp
from pilot import measure,sha,check,read,here,digest,W,rgb,anchors
def ff(*argv):
 return sp.check_output(['ffmpeg','-nostdin','-v','error','-xerror',*argv])
def audit(d,r,take,score,dest):
 ev=measure(d,r)
 batch=read(take/'trial.json')
 lock=digest(ev)
 check(lock==batch['screen']==read(here/'scope.json')['probes'],'study mismatch')
 src=take/'trial.mp4'
 check(sha(src)==batch['video'] and len(set(batch['rgb']))==len(batch['rgb'])==888,'source')
 rows=(take/'log').read_text().splitlines()
 check(not any(x.startswith(('danger ','body ')) for x in rows),'contact')
 path=np.asarray([[float(v) for v in x.split()[1:]] for x in rows if x.startswith('track ')])
 check(path.shape==(888,10) and np.isfinite(path).all() and np.max(abs(path[:,0]-np.arange(888)/24))<.00001,'path clock')
 # The camera can orbit or pull away. A rider cannot move tail first.
 nose=np.asarray([[float(v) for v in x.split()[1:]] for x in rows if x.startswith('nose ')])
 check(nose.shape==(888,4) and np.max(abs(nose[:,0]-path[:,0]))<.00001,'missing rider headings')
 check(np.max(abs(np.linalg.norm(nose[:,1:],axis=1)-1))<.0001,'heading length')
 travel=np.diff(path[:,7:10],axis=0)
 check(np.linalg.norm(travel,axis=1).min()>.01,'stalled')
 unit=travel/np.linalg.norm(travel,axis=1)[:,None]
 alignment=np.minimum((nose[:-1,1:]*unit).sum(1),(nose[1:,1:]*unit).sum(1))
 check(alignment.min()>.9,'rider heading mismatch at frame '+str(alignment.argmin()))
 angle=np.degrees(np.arccos(np.clip((path[:-1,4:7]*path[1:,4:7]).sum(axis=1),-1,1)))
 distance=np.linalg.norm(np.diff(path[:,1:4],axis=0),axis=1)
 check(angle.max()<2.5 and distance.max()<3.1,'discontinuous camera')
 movie=take/'scored.mp4'
 ff('-y','-i',src,'-i',score,'-map','0:v:0','-map','1:a:0','-c:v','copy','-c:a','aac','-b:a','192k','-movflags','+faststart',movie)
 for file in [src,movie]:
    bs=ff('-i',file,'-map','0:v','-c:v','copy','-f','hash','-')
    if file==src:base=bs
    else:check(base==bs,'video altered')
 info=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-show_frames','-show_entries','stream=width,height,codec_name,pix_fmt,avg_frame_rate,channels,sample_rate:frame=media_type,pts_time','-of','json',movie]))
 v,a=info['streams']
 check([v[k] for k in ('width','height','codec_name','pix_fmt','avg_frame_rate')]==[W,W*9//16,'h264','yuv420p','24/1'],'format')
 check(a['channels']==2 and a['sample_rate']=='48000' and a['codec_name']=='aac','audio')
 pts=np.array([float(x['pts_time']) for x in info['frames'] if x['media_type']=='video'])
 check(len(pts)==888 and np.max(abs(pts-np.arange(888)/24))<.00001,'frame clock')
 y=np.frombuffer(ff('-i',movie,'-map','0:a','-f','f32le','-'),dtype='<f4').reshape(-1,2)
 check(abs(len(y)-1776000)<=1024 and np.max(abs(y))<1 and np.isfinite(y).all(),'mix clipping or duration')
 diffs=[];prev=None;mae={};hashes=set()
 with sp.Popen(['ffmpeg','-nostdin','-v','error','-xerror','-i',movie,'-f','rawvideo','-pix_fmt','rgb24','-'],stdout=sp.PIPE) as p:
    for i in range(888):
        raw=p.stdout.read(W*W*27//16);hashes.add(rgb(raw))
        im=Image.frombytes('RGB',(W,W*9//16),raw)
        if i in anchors:
            ref=Image.open(d/f'p{i:03}-0.png')
            check(rgb(ref.tobytes())==batch['rgb'][i],'anchor mismatch')
            mae[i]=round(float(np.abs(np.asarray(im,float)-np.asarray(ref,float)).mean()),4)
        small=np.asarray(im.resize((256,144)),float)
        if prev is not None:diffs.append(round(float(np.abs(small-prev).mean()),4))
        prev=small
    check(not p.stdout.read() and p.wait()==0,'decode')
 check(len(hashes)==888 and min(diffs)>.2 and max(diffs)<30 and max(mae.values())<5,'cadence or drift '+str((min(diffs),max(diffs),mae)))
 metrics=dict(minForwardDot=round(float(alignment.min()),6),scope='37s continuous review',sha256=sha(movie),path=sha(take/'log'),screen=lock,frames=len(hashes),fps=24,dimensions=[W,W*9//16],seconds=batch['seconds'],maxCameraStep=round(distance.max(),4),maxAngle=round(angle.max(),4),peakDB=round(float(20*np.log10(np.max(abs(y)))),3),anchorMAE=mae,deltaRange=[min(diffs),max(diffs)])
 print(metrics)
 dest.mkdir(exist_ok=False)
 (dest/'wake.mp4').write_bytes(movie.read_bytes())
 (dest/'metrics.json').write_text(json.dumps(metrics,indent=2)+'\n')
 Image.open(d/'p087-0.png').save(dest/'poster.jpg',quality=95)
if __name__=='__main__':audit(*map(Path,sys.argv[1:]))
