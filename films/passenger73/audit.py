import json,subprocess as sp,os,numpy as np
from pathlib import Path
d=Path(os.environ['D']).resolve()/'site'
cfg=json.loads(Path('profile.json').read_text())
cuts=cfg['cuts']
names=Path('story.tsv').read_text().splitlines()
out=[]
def note(s):
 print(s,flush=True)
 out.append(s)
def decode(f,width,duration):
 video=d/f
 streams=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',video]))['streams']
 v,a=streams
 assert v['codec_name']=='h264' and v['width']==width and v['height']==width//2 and v['r_frame_rate']=='24/1'
 assert int(v['nb_frames'])==duration*24 and v['pix_fmt']=='yuv420p'
 assert a['codec_name']=='aac' and a['channels']==2 and int(a['sample_rate'])==48000
 assert all(abs(float(s['duration'])-duration)<.002 for s in streams)
 blob=video.read_bytes()
 assert 0<blob.index(b'moov')<blob.index(b'mdat') and len(blob)<100*1024**2
 data=sp.check_output(['ffmpeg','-threads','2','-loglevel','error','-xerror','-i',video,'-map','0:v','-vf','scale=128:64','-threads','1','-pix_fmt','gray','-fps_mode','passthrough','-f','rawvideo','-','-map','0:a','-f','null','-'])
 frames=np.frombuffer(data,np.uint8).reshape(duration*24,64,128)
 note(f"{f}  {len(blob)} bytes   {len(frames)} frames  {width} × {width//2}  AVC 24 fps   stereo AAC 48 kHz   video {v['duration']} s   audio {a['duration']} s   faststart  decode OK")
 return frames
hi=decode('passenger73.mp4',1280,180)
lo=decode('lite.mp4',896,180)
for i in range(6):
 assert np.array_equal(lo[i*720:(i+1)*720],decode(f'p{i+1}.mp4',896,30))
note('All 6 chapters match lite at every frame after 128 × 64 downsampling.')
for name,v in [('HD',hi),('lite',lo)]:
 y=v.mean((1,2))
 dif=np.abs(np.diff(v.astype(np.int16),axis=0)).mean((1,2))
 dark=np.flatnonzero(y<3)
 note(f'{name} Y<3 frames {dark.tolist()}. Adjacent identical Y planes {np.flatnonzero(dif==0).tolist()}.')
 assert np.all(dark>=4257) and np.all(dif[:4257]>0)
 scores=[round(float(dif[a-1]),3) for a,b in cuts[1:]]
 note(f'{name} all 40 planned cuts, adjacent mean absolute Y differences {scores}')
 if name=='HD':
  rows=['shot\tfirst\tlast\tmean_y\tstart_delta_y\tmin_internal_delta_y\ttime\tset\taction\tsound']
  for i,(a,b) in enumerate(cuts):
   rows.append(f'{i+1}\t{a}\t{b}\t{y[a:b+1].mean():.3f}\t{dif[a-1] if a else 0:.3f}\t{min(dif[a:b]):.3f}\t'+names[i])
  Path('review/shots.tsv').write_text('\n'.join(rows)+'\n')
for file in ['passenger73.mp4','lite.mp4']:
 r=sp.run(['ffmpeg','-nostats','-i',d/file,'-vn','-af','ebur128=peak=true','-f','null','-'],stderr=sp.PIPE,check=True)
 stats=r.stderr.decode().split('Summary:')[-1].strip()
 peak=float(stats.split('Peak:')[-1].split()[0])
 loud=float(stats.split('I:')[1].split()[0])
 assert -21<loud<-14 and peak < -1
 note(file+'\n'+stats)
note('PASS technical')
Path('review/technical.txt').write_text('\n'.join(out)+'\n')
