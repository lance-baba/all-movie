import hashlib, json, subprocess as sp,os
from pathlib import Path
import numpy as np
b=Path(os.environ['B'])
def save(name,v):Path('review/'+name+'.json').write_text(json.dumps(v,ensure_ascii=False,indent=2)+'\n')
info=json.loads(sp.check_output('ffprobe -v error -show_format -show_streams -show_chapters -of json film.mp4'.split()))
v,a=info['streams'][:2]
print(v['nb_frames'],v['duration'],a['duration'],v['avg_frame_rate'])
assert (v['codec_name'],a['codec_name'],v['width'],v['height'],v['pix_fmt'])==('h264','aac',640,360,'yuv420p')
assert int(v['nb_frames'])==6480 and float(v['duration'])==540 and v['avg_frame_rate']=='12/1'
assert abs(float(a['duration'])-540)<.01 and len(info['chapters'])==7
assert Path('film.mp4').read_bytes()[:500].find(b'moov')!=-1
save('decode',info)
x=sp.check_output('ffmpeg -v error -xerror -threads 3 -i film.mp4 -map 0:v:0 -vf scale=128:72 -pix_fmt gray -fps_mode passthrough -f rawvideo -'.split())
x=np.frombuffer(x,np.uint8).reshape((6480,72,128))
y=x.mean(axis=(1,2))
diff=np.mean(abs(np.diff(x.astype(np.int16),axis=0)),axis=(1,2))
assert y.min()>15 and not (diff==0).any()
def tracklog(path,label):
    return np.array([r.split()[1:] for r in path.read_text().splitlines() if r.startswith(label+' ')],float)
def final(label):
    x=tracklog(b/'render.log',label)
    if (b/'retake.log').exists():x[5232:5664]=tracklog(b/'retake.log',label)
    assert np.array_equal(x[:,0],np.arange(6480))
    return x
route=final('ROUTE')
lens=final('LENS')
speed=np.linalg.norm(np.diff(lens[:,1:4],axis=0),axis=1)
assert route[:,-1].sum()==0 and np.max(speed)<.08
save('frames',dict(frames=len(x),luma_min=y.min(),luma_max=y.max(),max_frame_delta=diff.max(),max_delta_at=int(diff.argmax()),frozen_pairs=int(sum(diff==0)),max_camera_step_m=speed.max(),camera_intersections=int(route[:,-1].sum()),sampled_clearance_m=route[:,1].min(),first_to_pickup=diff[5231],pickup_to_last=diff[5663]))
print('picture',diff.max(),diff.argmax(),speed.max(),route[:,1].min())
x=sp.check_output('ffmpeg -v error -xerror -i film.mp4 -map 0:a:0 -ac 1 -ar 16000 -f f32le -'.split())
x=np.frombuffer(x,'<f4')[:16000*540].reshape((540,16000))
rms=np.sqrt(np.mean(x*x,axis=1))
assert max(abs(x.flatten()))<1.001 and rms.min()>.0005
save('audio',dict(seconds=len(x),max_peak=float(np.max(abs(x))),min_second_rms=float(rms.min()),max_second_rms=float(rms.max()),dubbed_lines=len(Path('script.tsv').read_text().splitlines())))
