"""Decode the delivered MP4s and inspect both sides of every cut. No artistic signoff."""
from pathlib import Path
from PIL import Image
import numpy as np
import subprocess as sp
import json,os,re,hashlib,time
root=Path('review')
def save(path,data):
    path.write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def run(*cmd):return sp.check_output(cmd)
cfg=json.load(open('profile.json'))
cache=Path(os.environ['D'])
clips=['film.mp4','mobile.mp4']
meta={};levels={};play={}
for name,w in zip(clips,[720,360]):
    streams=json.loads(run('ffprobe','-v','error','-show_streams','-of','json',name))['streams']
    v,a=streams
    assert (v['codec_name'],a['codec_name'],v['width'],v['height'],v['pix_fmt'])==('h264','aac',w,w*16//9,'yuv420p')
    assert int(v['nb_frames'])==528 and v['avg_frame_rate']=='24/1' and abs(float(a['duration'])-cfg["frames"]/24)<.05
    raw=Path(name).read_bytes()
    assert 0<raw.find(b'moov')<raw.find(b'mdat')
    meta[name]={'frames':528,'size':[w,w*16//9],'seconds':float(v['duration']),'audio':float(a['duration']),'faststart':True,'bytes':len(raw),'sha256':sha(name)}
    log=sp.run(['ffmpeg','-nostdin','-hide_banner','-xerror','-i',name,'-af','ebur128=peak=true','-f','null','-'],check=True,stderr=sp.PIPE).stderr.decode()
    loud=float(re.findall(r'I:\s+([-\d.]+) LUFS',log)[-1])
    peak=float(re.findall(r'Peak:\s+([-\d.]+) dBFS',log)[-1])
    assert -26<loud<-11 and peak<-.5
    levels[name]=dict(LUFS=loud,dBFS=peak)
    for second in [0,7.5,19.8,21.75]:
        frame=run('ffmpeg','-v','error','-ss',str(second),'-i',name,'-frames:v','1','-pix_fmt','rgb24','-f','rawvideo','-')
        assert len(frame)==w*w*16//9*3
    play[name]={'local_seek_seconds':[0,7.5,19.8,21.75],'physical_phone_test':False}
save(root/'decode.json',meta);save(root/'audio.json',levels)
frames=np.frombuffer(run('ffmpeg','-v','error','-i','film.mp4','-vf','scale=180:320','-pix_fmt','rgb24','-f','rawvideo','-'),np.uint8).reshape(528,320,180,3)
assert frames.mean((1,2,3)).min()>5
delta=np.mean(abs(np.diff(frames.astype(np.int16),axis=0)),axis=(1,2,3))
assert np.median(delta)>0 # Deliberate pauses, count identical adjacent frames below.
def sheet(seq,cols,file):
    im=Image.new('RGB',(180*cols,320*((len(seq)+cols-1)//cols)))
    for j,i in enumerate(seq):im.paste(Image.fromarray(frames[i]),(180*(j%cols),320*(j//cols)))
    im.save(file,quality=95)
edges=[j for start,end in cfg['cuts'][1:] for j in [start-1,start]]
sheet(edges,6,root/'cuts.jpg')
sheet([int(x) for x in np.linspace(19,len(frames)-9,20)],5,'sheet.jpg')
sheet([v for a,b in cfg['cuts'] for v in (a,(a+b)//2,b)],6,root/'actions.jpg')
save(root/'frames.json',{'native_rays':[414,736],'adjacent_identical':int((delta==0).sum()),'min_change':float(min(delta)),'tracer':sha(cache/'tracer.h'),'grid':sha(cache/'stage/volume.bin'),'mesh':sha(cache/'stage/mesh.bin')})
assert sha(cache/'tracer.h')==json.load(open('../../lib/cinema/core.json'))['tracer']
sp.run(['ffmpeg','-loglevel','error','-y','-i','film.mp4','-vf','select=eq(n\\,162)','-frames:v','1','-q:v','2','cover.jpg'],check=True)
start=time.monotonic()
sp.run(['ffplay','-v','error','-autoexit','-nostats','-hide_banner','-noframedrop','film.mp4'],check=True,timeout=60,env={**os.environ,'SDL_AUDIODRIVER':'dummy','SDL_VIDEODRIVER':'dummy','SDL_RENDER_DRIVER':'software'})
duration=time.monotonic()-start
assert 21<duration<40
play['ffplay']={'seconds':round(duration,2),'display':'SDL dummy, software, no frame drop','listened':False}
save(root/'playback.json',play)
Path('SHA256SUMS').write_text(''.join(sha(p)+'  '+p+'\n' for p in clips+['cover.jpg','sheet.jpg']))
save(root/'results.json',dict(digest=sha('SHA256SUMS'),lock=sha('lock.json'),technical=dict(decode='review/decode.json',frames='review/frames.json',audio='review/audio.json',cuts='review/cuts.jpg',playback='review/playback.json'),technical_pass=True,art_direction={'passed':False},normal_speed_review={'passed':False}))
print(meta,levels,play)
