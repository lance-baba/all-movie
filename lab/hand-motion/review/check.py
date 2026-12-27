"""Full-stream decoding, contact metrics, shot boundaries and release evidence."""
import hashlib,json,sys,subprocess as sp
from pathlib import Path
from PIL import Image
import numpy as np
sys.path.insert(0,'.')
from shoot import key
def save(name,x):
    Path('review/'+name+'.json').write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n')
def digest(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()
profile=json.loads(Path('profile.json').read_text())
m=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,nb_frames,pix_fmt,duration,avg_frame_rate','-of','json','demo.mp4']))
assert len(m['streams'])==1
v=m['streams'][0]
assert (v['codec_name'],v['pix_fmt'],v['width'],v['height'],v['avg_frame_rate'],float(v['duration']))==('h264','yuv420p',640,360,'24/1',12.)
save('audio',dict(audioStreams=0,purpose='Silent hand animation study'))
sel=[a+b for a in (0,96,192) for b in (0,13,24,40,60,80,95)]
sheet=Image.new('RGB',(7*240,3*135))
means=[]
with sp.Popen(['ffmpeg','-v','error','-xerror','-i','demo.mp4','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as p:
    for i in range(profile['frames']):
        raw=p.stdout.read(640*360*3)
        assert len(raw)==640*360*3
        means.append(float(np.frombuffer(raw,dtype='uint8').mean()))
        if i in sel:
            k=sel.index(i)
            sheet.paste(Image.frombytes('RGB',(640,360),raw).resize((240,135)),(240*(k%7),135*(k//7)))
    assert not p.stdout.read(1) and p.wait()==0
assert min(means)>10
save('decode',dict(frames=len(means),minMeanRGB=min(means),maxMeanRGB=max(means),**m))
sheet.save('review/cuts.jpg',quality=90)
metrics=[]
for start,end in profile['cuts']:
    tracks,gaps,floor=zip(*(key(i) for i in range(start,end+1)))
    pts=np.array(tracks)[:,4:24,:]
    speed=np.linalg.norm(np.diff(pts,axis=0),axis=-1)
    assert min(gaps)>-.5 and min(floor)>0
    metrics.append(dict(range=[start,end],minProxyGapMM=min(gaps),minDigitTableMM=min(floor),maxMotionMMperFrame=float(speed.max())))
save('frames',metrics)
tracked=['index.html','viewer.js','style.css','catalog.json','motions.bin','demo.mp4','poster.jpg','hand-motion-kit.zip']
test=json.loads(Path('review/playback.json').read_text())
assert test['playedToEnd']==12 and not test['errors']
for f in tracked:
    assert test['assets']['' if f=='index.html' else f]==digest(f)
Path('SHA256SUMS').write_text(''.join(f'{digest(f)}  {f}\n' for f in tracked))
save('results',dict(technical=dict(decode='review/decode.json',cuts='review/cuts.jpg',audio='review/audio.json',frames='review/frames.json',playback='review/playback.json'),
                    digest=digest('SHA256SUMS'),lock=digest('lock.json'),technical_pass=True,
                    normal_speed_review=dict(passed=False),art_direction=dict(passed=False),reuse_approved=False))
