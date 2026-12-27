"""Full-stream decoding, contact metrics, shot boundaries and release evidence."""
import os, hashlib,json,sys,subprocess as sp
from pathlib import Path
from PIL import Image
import numpy as np
sys.path.insert(0,'.')
from shoot import key,record
def save(name,x):
    Path('review/'+name+'.json').write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n')
def digest(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()
profile=json.loads(Path('profile.json').read_text())
m=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,nb_frames,pix_fmt,duration,avg_frame_rate','-of','json','demo.mp4']))
assert len(m['streams'])==1
v=m['streams'][0]
assert (v['codec_name'],v['pix_fmt'],v['width'],v['height'],v['avg_frame_rate'],float(v['duration']))==('h264','yuv420p',640,360,'24/1',24.)
save('audio',dict(audioStreams=0,purpose='Silent hand animation study'))
sel=[a+b for a in range(0,576,96) for b in (0,13,24,40,60,80,95)]
sheet=Image.new('RGB',(7*240,6*135))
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
raw=Path(os.environ['B'])/'render.log'
a=np.array([row.split()[1:] for row in raw.read_text().splitlines() if row.startswith('SKIN ')],float)
assert a.shape==(576,9) and np.array_equal(a[:,0],np.arange(576))
assert np.isfinite(a).all() and a[:,1].min()>=0 and a[:,3].min()>0
values=np.array(json.loads(Path('monitor.json').read_text()))
assert values.shape==(288,8)
track=np.fromfile(Path(os.environ['B'])/'track.bin','<f4').reshape(288,30,3)
assert np.array_equal(np.array([record(key(i)) for i in range(288)],'<f4'),track)
metrics=[]
for number,(start,end) in enumerate(profile['cuts']):
    shot=a[start:end+1]
    n=number%3
    held=shot[values[n*96:n*96+96,7]==1]
    padGap=held[:,4:6 if n==0 else 9].max()
    assert padGap<.1 and len(held)>12
    metrics.append(dict(range=[start,end],minVertexGapMM=shot[:,1].min(),
                        maxCorrectionMM=shot[:,2].max(),minSkinTableMM=shot[:,3].min(),
                        heldFrames=len(held),maxHeldTipNearestVertexGapMM=padGap))
save('frames',metrics)
tracked=['index.html','viewer.js','style.css','monitor.json','demo.mp4','old.mp4','poster.jpg','hand-contact-kit.zip']
test=json.loads(Path('review/playback.json').read_text())
assert test['playedToEnd']==24 and not test['errors']
for f in tracked:
    assert test['assets']['' if f=='index.html' else f]==digest(f)
Path('SHA256SUMS').write_text(''.join(f'{digest(f)}  {f}\n' for f in tracked))
save('results',dict(technical=dict(decode='review/decode.json',cuts='review/cuts.jpg',audio='review/audio.json',frames='review/frames.json',playback='review/playback.json'),
                    digest=digest('SHA256SUMS'),lock=digest('lock.json'),technical_pass=True,
                    normal_speed_review=dict(passed=False),art_direction=dict(passed=False),reuse_approved=False))
