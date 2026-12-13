"""Decode all frames, check cut continuity, duration and stereo audio."""
import subprocess as sp, numpy as np, json, sys
from pathlib import Path
path=Path(sys.argv[1])/'lanchuan.mp4'
meta=json.loads(sp.check_output(['ffprobe','-loglevel','error','-show_streams','-of','json',path]))
v,a=meta['streams']
assert [v[k] for k in ['width','height','r_frame_rate','nb_frames','pix_fmt']]==[1280,640,'24/1','720','yuv420p']
assert a['channels']==2 and float(v['duration'])==float(a['duration'])==30
data=path.read_bytes()
assert 0<data.find(b'moov')<data.find(b'mdat')
def decode(*args):
 return sp.check_output(['ffmpeg','-threads','3','-loglevel','error','-xerror','-i',path,*args,'-'])
frames=np.frombuffer(decode('-an','-vf','scale=144:72','-pix_fmt','gray','-f','rawvideo'),np.uint8).astype('f').reshape(720,72,144)
delta=np.abs(np.diff(frames,axis=0)).mean(axis=(1,2))
assert min(delta)>0
expected=np.arange(72,720,72)
actual=np.sort(np.argsort(delta)[-9:])+1
print('Detected edits',actual.tolist(),'minimum motion',delta.min())
assert np.array_equal(actual,expected)
samples=np.frombuffer(decode('-vn','-ac','2','-ar','44100','-f','f32le'),'<f4').reshape(-1,2)
assert np.isfinite(samples).all() and np.abs(samples[:,0]-samples[:,1]).mean()>.002
assert abs(samples).max()<1
for i in range(10):
 shot=frames[i*72:(i+1)*72]
 sound=samples[i*3*44100:(i+1)*3*44100]
 rms=np.sqrt(np.mean(sound**2))
 assert rms>.02 and shot.std()>14
 print('%02d  average luma %5.1f  rms %5.3f'%(i+1,shot.mean(),rms))
print('Stereo peak',abs(samples).max(),'fast start',data.find(b'moov'),'file size',len(data))
