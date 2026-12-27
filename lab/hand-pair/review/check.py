"""Full-stream decoding, contact metrics, shot boundaries and release evidence."""
import os, hashlib,json,sys,subprocess as sp
from pathlib import Path
from PIL import Image
import numpy as np
sys.path.insert(0,'.')
from shoot import pose,track,metrics
def save(name,x):
    Path('review/'+name+'.json').write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n')
def digest(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()
profile=json.loads(Path('profile.json').read_text())
m=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,nb_frames,pix_fmt,duration,avg_frame_rate','-of','json','demo.mp4']))
assert len(m['streams'])==1
v=m['streams'][0]
assert (v['codec_name'],v['pix_fmt'],v['width'],v['height'],v['avg_frame_rate'],float(v['duration']))==('h264','yuv420p',640,360,'24/1',9.)
save('audio',dict(audioStreams=0,purpose='Silent hand animation study'))
sel=[0,15,24,35,43,48,52,55,58,72,89,106,121,132,140,149,157,164,174,184,215]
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
raw=Path(os.environ['B'])/'render.log'
a=np.array([row.split()[1:] for row in raw.read_text().splitlines() if row.startswith('GRIP ')],float)
assert a.shape==(432,10) and np.array_equal(a[:,0],np.repeat(np.arange(216),2))
assert np.isfinite(a).all() and a[:,2].min()>=0 and a[:,4].min()>0
a=a.reshape(216,2,10)
ps=[pose(i/24) for i in range(216)]
data=np.array([np.vstack([track(p['left'],p['bottle']),track(p['right'],p['cap']),[p['angle'],0,0]]) for p in ps],'<f4')
tr=np.fromfile(Path(os.environ['B'])/'track.bin','<f4').reshape(216,61,3)
assert np.array_equal(tr,data)
turn=np.array([p['phase']=='turn' for p in ps])
assert a[turn,:,5:].max()<.1
assert a[35:146,0,5:].max()<.1
assert a[127:184,1,5:].max()<.1
assert np.all(np.diff(tr[:,60,0])>=0)
assert np.allclose(tr[184:,54,1],18.5)
summary=np.array([metrics(p) for p in ps])
assert summary[:,:7].min()>-.1 and summary[:,7:9].max()<46
save('frames',dict(turnFrames=int(turn.sum()),maxHeldPadDistance=float(a[turn,:,5:].max()),
     closestSkinTableMM=a[:,:,4].min(),minInterHandDigitCapsuleGapMM=summary[:,1].min(),
     maxWristBend=summary[:,7:9].max(),maxSkinAdjustmentMM=a[:,:,3].max(),
     minOpposingHandToLidMM=summary[:,5].min(),minOpposingHandToNeckMM=summary[:,6].min()))
tracked=['index.html','viewer.js','style.css','monitor.json','demo.mp4','poster.jpg','pair-kit.zip']
test=json.loads(Path('review/playback.json').read_text())
assert test['playedToEnd']==9 and not test['errors']
for f in tracked:
    assert test['assets']['' if f=='index.html' else f]==digest(f)
Path('SHA256SUMS').write_text(''.join(f'{digest(f)}  {f}\n' for f in tracked))
save('results',dict(technical=dict(decode='review/decode.json',cuts='review/cuts.jpg',audio='review/audio.json',frames='review/frames.json',playback='review/playback.json'),
                    digest=digest('SHA256SUMS'),lock=digest('lock.json'),technical_pass=True,
                    normal_speed_review=dict(passed=False),art_direction=dict(passed=False),reuse_approved=False))
