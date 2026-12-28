"""Offline transport, frame and A/V checks. Run from the episode directory."""
from pathlib import Path
import subprocess as sp, hashlib, os, json,re
import numpy as np
from PIL import Image,ImageDraw
from scipy.io import wavfile
def record(name,o):
    Path('review/'+name+'.json').write_text(json.dumps(o,indent=2,ensure_ascii=False)+'\n')
name='sofa-720.mp4'
def ff(*args):
    return sp.check_output(['ffmpeg','-v','error','-xerror','-i',name,*args])
report=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,profile,width,height,duration,r_frame_rate,nb_frames,pix_fmt,sample_rate,channels,start_time','-of','json',name]))
v,a=report['streams']
assert (v['width'],v['height'],v['pix_fmt'],v['r_frame_rate'],v['codec_name'])==(720,1280,'yuv420p','12/1','h264')
assert int(v['nb_frames'])==720 and all(abs(float(x['duration'])-60)<1e-5 for x in [v,a])
assert int(a['sample_rate'])==48000 and a['codec_name']=='aac' and a['channels']==1
raw=Path(name).read_bytes()
assert raw.index(b'moov')<raw.index(b'mdat')
report['moov_before_mdat']=True
report['size']=len(raw)
record('decode',report)
pcm=np.frombuffer(ff('-vn','-f','f32le','-ac','1','pipe:1'),'<f')
fs,src=wavfile.read('minute/voice/read.wav')
measure=sp.run(['ffmpeg','-nostats','-i',name,'-vn','-af','ebur128=peak=true','-f','null','-'],capture_output=True,check=True).stderr.decode().split('Integrated loudness:')[-1]
peak=float(re.search(r'Peak:\s*(-?[\d.]+)',measure).group(1))
loudness=float(re.search(r'I:\s*(-?[\d.]+)',measure).group(1))
assert peak<0 and -24<loudness<-12
assert 0<=len(pcm)-len(src)<1024
corr=float(np.corrcoef(pcm[:len(src)],src)[0,1])
assert corr>.97
def when(s):
    m,s=s.split(':')[-2:]
    return 60*int(m)+float(s.replace(',','.'))
intervals=[(when(a),when(b)) for a,b in re.findall(r'(\d+:\d+:\d+,\d+) --> (\d+:\d+:\d+,\d+)',Path('minute/zh.srt').read_text())]
assert len(intervals)==19 and all(0<=a<b<60 for a,b in intervals)
loud=[round(float(10*np.log10(np.mean(pcm[round(a*fs):round(b*fs)]**2))),2) for a,b in intervals]
assert min(loud)>-33
record('audio',dict(true_peak=peak,integrated_LUFS=loudness,corr_vs_read=corr,dialogue_rms_db=loud,samples_before_padding=len(src),decoded=len(pcm)))
cuts=json.load(open('profile.json'))['cuts']
samples={i for a,b in cuts for i in [a,(a+b)//2,b]}
samples.update(round((a+b)*6) for a,b in intervals)
sh=Image.new('RGB',(7*136,3*254),'#1d2124')
pen=ImageDraw.Draw(sh)
lines={round((a+b)*6):j for j,(a,b) in enumerate(intervals)}
means=[];dev=[];changes=[];last=None;dist=[]
with sp.Popen(['ffmpeg','-v','error','-xerror','-i',name,'-an','-f','rawvideo','-pix_fmt','rgb24','pipe:1'],stdout=sp.PIPE) as p:
    for i in range(720):
        rgb=p.stdout.read(720*1280*3)
        assert len(rgb)==720*1280*3
        arr=np.frombuffer(rgb,np.uint8).reshape(1280,720,3)
        luma=arr[:,:,:].astype('f').mean(axis=2)
        means.append(float(luma.mean()))
        dev.append(float(luma.std()))
        if last is not None:changes.append(float(abs(last-luma).mean()))
        last=luma
        if i in lines:
            px=lines[i]%7*136;py=lines[i]//7*254
            sh.paste(Image.fromarray(arr).resize((135,240),Image.Resampling.LANCZOS),(px,py))
            pen.text((px+7,py+240),f'{i/12:05.2f}',fill='#ffcb6f')
        if i in samples:
            f=Path(os.environ['B'])/'stills'/f'{i:03}.jpg'
            if f.exists():
                compare=np.asarray(Image.open(f),dtype='f')
                dist.append(float(abs(compare[:512]-np.asarray(Image.fromarray(arr).resize((360,640)),dtype="f")[:512]).mean()))
    assert not p.stdout.read(1) and p.wait()==0
assert len(dist)>=78 and max(dist)<10
assert min(means)>20 and min(dev)>5
sh.save('review/dialogue.jpg',quality=93)
log=(Path(os.environ['B'])/'movie.log').read_text().splitlines()
arms=[x.split() for x in log if x.startswith('arm ')]
contact=max(float(x[-1]) for x in arms if x[4]!='0')
assert contact<.651
record('frames',dict(frame_count=len(means),mean_range=[min(means),max(means)],lowest_std=min(dev),consecutive_mad_min=min(changes),exact_repeats=sum(x==0 for x in changes),comparisons=len(dist),mean_rgb_error_max=max(dist),max_contact_arm_length=contact,shots=[dict(first=a,end=b,cut_delta=changes[a-1] if a else None) for a,b in cuts]))
print('Full decode OK.',len(means),'frames,',len(cuts),'shots,',len(intervals),'lines,',loudness,'LUFS,',corr,'correlation. Max crop difference',max(dist))
