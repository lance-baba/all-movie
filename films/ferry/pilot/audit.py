"""Measure a pilot against its lossless frames. Never grant visual approval."""
import hashlib, json, subprocess as sp, sys
from pathlib import Path
import numpy as np
from PIL import Image

def require(ok,why):
    if not ok:raise ValueError(why)
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def rgb(p):
    return np.asarray(Image.open(p).convert('RGB'),np.float32)
def stats(a):
    return [round(float(fn(a)),5) for fn in (np.min,np.mean,np.max)]
def psnr(a,b):
    return 10*np.log10(255**2/np.mean((a-b)**2,dtype=np.float64))

base=Path(sys.argv[1])
shot=base/'trials/0'
movie=base/'haiyan.mp4'
ref=rgb(Path(__file__).resolve().parents[3]/'lab/haiyan/review/haiyan-hero.webp')
info=json.loads(sp.check_output(['ffprobe','-v','error','-of','json','-show_streams',movie]))
v,a=info['streams']
require((v['codec_name'],v['width'],v['height'],v['avg_frame_rate'],v['pix_fmt'],
         int(v['nb_frames']),float(v['duration']))==('h264',1600,800,'24/1','yuv420p',72,3.0),'video')
require(a['codec_name']=='aac' and a['channels']==2 and int(a['sample_rate'])==48000
        and abs(float(a['duration'])-3)<.022,'sound')
def elementary(video):
    return sp.check_output(['ffmpeg','-v','error','-i',video,'-map','0:v','-c','copy','-f','h264','-'])
require(elementary(movie)==elementary(shot/'pilot.mp4'),'video re-encoded')
data=movie.read_bytes()
require(0<data.index(b'moov')<data.index(b'mdat'),'slow start')

contacts=np.loadtxt(base/'contact.txt')
require(np.array_equal(contacts[:,0],np.arange(72)) and contacts.shape==(72,5),'contact coverage')
require(np.max(contacts[:,3:])<.1 and np.min(np.diff(contacts[:57,2]))>=-1e-5,'contact or piston')
sign=[];changes=[];luma=[];scores=[];files=[];previous=None
with sp.Popen(['ffmpeg','-v','error','-xerror','-i',movie,'-an','-pix_fmt','rgb24','-f','rawvideo','-'],
              stdout=sp.PIPE) as proc:
    for i in range(72):
        p=shot/f'{i}.ppm'
        files.append(sha(p))
        raw=rgb(p)
        im=np.frombuffer(proc.stdout.read(800*1600*3),np.uint8).reshape(800,1600,3).astype(np.float32)
        if i==0:
            first={'mae':float(abs(ref-raw).mean()),'PSNR_dB':psnr(ref,raw),'delivered_PSNR_dB':psnr(ref,im)}
            require(first['mae']<1.5 and first['PSNR_dB']>40,'drift from still')
        scores.append(psnr(raw,im))
        luma.append(im.mean())
        if i:changes.append(abs(im-previous).mean())
        previous=im
        # Score the lower green light against the fixed paint in both rear posts.
        sign.append([int(np.sum((port[:,:,1]-port[:,:,0]>65)&(port[:,:,1]>200))) for port in
                     (im[387:430,418:465],im[365:417,745:818])])
    require(not proc.stdout.read(1) and proc.wait()==0,'decode')
require(len(set(files))==72 and min(changes)>.25 and max(changes)<3*np.median(changes),'duplicate or jump')
require(min(scores)>32 and max(abs(np.diff(luma)))<1,'compression or brightness spike')
require(np.min(sign[60:])>np.max(sign[:60]),'green before stop or missing signal')
out=dict(video=sha(movie), frames=72, fps=24, width=1600, height=800, audio='AAC stereo 48000 Hz',
         unchangedVideoStream=True, firstFrame=first, ranges='min / mean / max',
         decodedPSNR_dB=stats(scores), decodedAdjacentMAE=stats(changes),meanRGB=stats(luma),
         worstMeanStep=float(max(abs(np.diff(luma)))), firstGreen=60,
         rodContactMax_mm=float(contacts[:,3].max()),barrelLengthDriftMax_mm=float(contacts[:,4].max()),
         linkageLength_m=stats(contacts[:,2]),rawFrameHashes=files)
print(json.dumps(out,indent=2))
