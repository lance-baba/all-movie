"""Verify both MP4s against the approved edit. Technical checks do not approve creative work."""
from pathlib import Path
from PIL import Image
import numpy as np
import subprocess as sp
import json,os,re,hashlib,time

root=Path('review')
root.mkdir(exist_ok=True)
def save(path,data):
    path.write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def run(*cmd):return sp.check_output(cmd)
def audio_hash(path):
    return run('ffmpeg','-v','error','-i',path,'-map','0:a:0','-c:a','copy','-f','hash','-hash','SHA256','-').decode().strip()
cfg=json.load(open('profile.json'))
cache=Path(os.environ['D'])
clips={'film.mp4':1080,'phone.mp4':540}
approved=audio_hash(cache/'sound.m4a')
fps,count=cfg['fps'],cfg['frames']
meta={};levels={};play={}
for name,w in clips.items():
    v,a=json.loads(run('ffprobe','-v','error','-show_streams','-of','json',name))['streams']
    assert (v['codec_name'],a['codec_name'],v['width'],v['height'],v['pix_fmt'])==('h264','aac',w,w*16//9,'yuv420p')
    assert int(v['nb_frames'])==count and v['avg_frame_rate']==f'{fps}/1'
    assert all(abs(float(x['duration'])-count/fps)<.02 for x in [v,a])
    assert a['sample_rate']=='48000' and a['channels']==2 and audio_hash(name)==approved
    raw=Path(name).read_bytes()
    assert 0<raw.find(b'moov')<raw.find(b'mdat')
    meta[name]={'frames':count,'fps':fps,'size':[w,w*16//9],'seconds':float(v['duration']),'audio':float(a['duration']),'faststart':True,'bytes':len(raw),'sha256':sha(name)}
    log=sp.run(['ffmpeg','-nostdin','-hide_banner','-xerror','-i',name,'-af','ebur128=peak=true','-f','null','-'],check=True,stderr=sp.PIPE).stderr.decode()
    loud=float(re.findall(r'I:\s+([-\d.]+) LUFS',log)[-1])
    peak=float(re.findall(r'Peak:\s+([-\d.]+) dBFS',log)[-1])
    assert -26<loud<-11 and peak<-.5
    levels[name]=dict(LUFS=loud,dBTP=peak,approved_aac=approved)
    points=[0,5,11.6,14.4,15.58,20.8]
    for second in points:
        frame=run('ffmpeg','-v','error','-ss',str(second),'-i',name,'-frames:v','1','-pix_fmt','rgb24','-f','rawvideo','-')
        assert len(frame)==w*w*16//9*3
    play[name]={'local_seek_seconds':points,'physical_phone_test':False}
save(root/'decode.json',meta);save(root/'audio.json',levels)
frames=np.frombuffer(run('ffmpeg','-v','error','-i','film.mp4','-vf','scale=180:320','-pix_fmt','rgb24','-f','rawvideo','-'),np.uint8).reshape(count,320,180,3)
brightness=frames.mean((1,2,3))
assert brightness.min()>5 and brightness.max()<245
delta=np.mean(abs(np.diff(frames.astype(np.int16),axis=0)),axis=(1,2,3))
assert np.median(delta)>0
def sheet(seq,cols,file):
    im=Image.new('RGB',(180*cols,320*((len(seq)+cols-1)//cols)))
    for j,i in enumerate(seq):im.paste(Image.fromarray(frames[i]),(180*(j%cols),320*(j//cols)))
    im.save(file,quality=95)
edges=[j for start,end in cfg['cuts'][1:] for j in [start-1,start]]
sheet(edges,4,root/'cuts.jpg')
sheet([int(x) for x in np.linspace(0,count-1,20)],5,'sheet.jpg')
sheet([v for a,b in cfg['cuts'] for v in (a,(a+b)//2,b)],3,root/'actions.jpg')
save(root/'frames.json',{'native_rays':[1080,1920],'adjacent_identical':int((delta==0).sum()),'min_change':float(min(delta)),'tracer':sha(cache/'tracer.h'),'grid':sha(cache/'stage/volume.bin'),'mesh':sha(cache/'stage/mesh.bin')})
assert sha(cache/'tracer.h')==json.load(open('../../lib/cinema/core.json'))['tracer']
start=time.monotonic()
sp.run(['ffplay','-v','error','-autoexit','-nostats','-hide_banner','-noframedrop','film.mp4'],check=True,timeout=60,env={**os.environ,'SDL_AUDIODRIVER':'dummy','SDL_VIDEODRIVER':'dummy','SDL_RENDER_DRIVER':'software'})
duration=time.monotonic()-start
assert abs(duration-count/fps)<2
play['ffplay']={'seconds':round(duration,2),'display':'SDL dummy, software, no frame drop','listened':False}
save(root/'playback.json',play)
Path('SHA256SUMS').write_text(''.join(sha(p)+'  '+p+'\n' for p in [*clips,'bed.m4a','cover.jpg','sheet.jpg','index.html']))
result=dict(digest=sha('SHA256SUMS'),lock=sha('lock.json'),technical=dict(decode='review/decode.json',frames='review/frames.json',audio='review/audio.json',cuts='review/cuts.jpg',playback='review/playback.json'),technical_pass=True)
for key in ['art_direction','normal_speed_review']:
    record=root/(key+'.md')
    result[key]=dict(passed=False)
    if record.exists() and result['digest'] in record.read_text() and result['lock'] in record.read_text() and '结论：通过' in record.read_text():
        result[key]=dict(passed=True,record=str(record))
save(root/'results.json',result)
print(meta,levels,play)
