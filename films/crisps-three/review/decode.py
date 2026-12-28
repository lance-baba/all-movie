import hashlib, json, subprocess as sp,os
from pathlib import Path
import numpy as np
b=Path(os.environ['B'])
def save(name,v):Path('review/'+name+'.json').write_text(json.dumps(v,ensure_ascii=False,indent=2)+'\n')
info=json.loads(sp.check_output('ffprobe -v error -show_format -show_streams -show_chapters -of json film.mp4'.split()))
v,a=info['streams'][:2]
print(v['nb_frames'],v['duration'],a['duration'],v['avg_frame_rate'])
assert (v['codec_name'],a['codec_name'],v['width'],v['height'],v['pix_fmt'])==('h264','aac',1280,720,'yuv420p')
assert int(v['nb_frames'])==2700 and float(v['duration'])==180 and v['avg_frame_rate']=='15/1'
assert abs(float(a['duration'])-180)<.01 and len(info['chapters'])==8
assert Path('film.mp4').read_bytes()[:500].find(b'moov')!=-1
save('decode',info)
x=sp.check_output('ffmpeg -v error -xerror -threads 3 -i film.mp4 -map 0:v:0 -vf scale=128:72 -pix_fmt gray -fps_mode passthrough -f rawvideo -'.split())
x=np.frombuffer(x,np.uint8).reshape((2700,72,128))
y=x.mean(axis=(1,2))
diff=np.mean(abs(np.diff(x.astype(np.int16),axis=0)),axis=(1,2))
assert y.min()>15 and not (diff==0).any()
frames=[r.split() for r in (b/os.environ.get('TRACE','full.log')).read_text().splitlines() if r.startswith('ROUTE ')]
lens=np.array([r.split()[1:] for r in (b/os.environ.get('TRACE','full.log')).read_text().splitlines() if r.startswith('LENS ')],float)
assert [int(r[1]) for r in frames]==list(range(2700))
assert np.array_equal(lens[:,0],np.arange(2700))
assert np.isfinite(lens).all()
cuts=json.loads(Path('profile.json').read_text())['cuts']
assert len(cuts)==77 and [int(r[1]) for r in frames if r[1]==r[3]]==[a for a,e in cuts]
speed=np.linalg.norm(np.diff(lens[:,1:4],axis=0),axis=1)
mask=np.ones(len(speed),bool)
mask[[a-1 for a,e in cuts[1:]]]=False
cross=sum(int(r[-1]) for r in frames)
print('steps',speed[mask].max(),'camera intersections',cross,'brightest',y.max(),'darkest',y.min())
assert cross==0
save('frames',dict(frames=len(x),shots=len(cuts),luma_min=y.min(),luma_max=y.max(),max_in_shot_delta=diff[mask].max(),max_delta_at=int(np.argmax(diff*mask)),frozen_pairs=int(sum(diff==0)),max_camera_step_m=speed[mask].max(),camera_intersections=cross))
x=sp.check_output('ffmpeg -v error -xerror -i film.mp4 -map 0:a:0 -ac 1 -ar 16000 -f f32le -'.split())
x=np.frombuffer(x,'<f4')[:16000*180].reshape((180,16000))
rms=np.sqrt(np.mean(x*x,axis=1))
assert max(abs(x.flatten()))<1.001 and rms.min()>.0005
save('audio',dict(seconds=len(x),max_peak=float(np.max(abs(x))),min_second_rms=float(rms.min()),max_second_rms=float(rms.max()),dubbed_lines=len(Path('script.tsv').read_text().splitlines())))
