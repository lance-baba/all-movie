"""Decode all frames, check cut continuity, end text, duration and audio transients."""
import subprocess as sp, numpy as np, json, sys
from pathlib import Path
path=Path(sys.argv[1])/'catch.mp4'
meta=json.loads(sp.check_output(['ffprobe','-loglevel','error','-show_streams','-of','json',path]))
v,a=meta['streams']
assert [v[k] for k in ['width','height','r_frame_rate','nb_frames','pix_fmt']]==[1152,576,'24/1','720','yuv420p']
assert a['channels']==2 and float(v['duration'])==float(a['duration'])==30
data=path.read_bytes()
assert 0<data.find(b'moov')<data.find(b'mdat')
def decode(*args):
 return sp.check_output(['ffmpeg','-threads','3','-loglevel','error','-xerror','-i',path,*args,'-'])
frames=np.frombuffer(decode('-an','-vf','scale=144:72','-pix_fmt','gray','-f','rawvideo'),np.uint8).astype('f').reshape(720,72,144)
delta=np.abs(np.diff(frames[:648],axis=0)).mean(axis=(1,2))
assert min(delta)>0
# Downsampling thin strokes to 1/8 size averages them into the background.
# Check actual title contrast at source resolution.
title=np.frombuffer(decode('-ss','28.54','-frames:v','1','-an','-pix_fmt','gray','-f','rawvideo'),np.uint8).reshape(576,1152)
assert (title[245:331,300:852]>165).sum()>400 and title[:200].max()<30
print('Frames 0–647 median delta',np.median(delta),'minimum',min(delta),'end line maximum',frames[685].max())
samples=np.frombuffer(decode('-vn','-ac','2','-ar','44100','-f','f32le'),'<f4').reshape(-1,2)
assert np.isfinite(samples).all() and np.abs(samples[:,0]-samples[:,1]).mean()>.002
for t in [.2,1.5,9.9,13.72,23.25,24.30,26.962]:
 def rms(a,b):return np.sqrt(np.mean(samples[int(a*44100):int(b*44100)]**2))
 pre,contact=rms(t-.1,t-.02),rms(t,t+.08)
 print(t,'before / at contact',round(float(pre),3),round(float(contact),3))
 assert contact>pre
