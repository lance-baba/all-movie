"""Inspect the actual viewing files, including all PTS and both sides of cuts."""
from pathlib import Path
import hashlib, json, os, subprocess as sp
import numpy as np
d=Path(os.environ['D'])
site=d/'site'
root=Path('review')
def digest(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def cmd(*args):
 return sp.check_output(list(map(str,args)))
def out(name,obj):
 (root/(name+'.json')).write_text(json.dumps(obj,ensure_ascii=False,indent=2)+'\n')
def keyframe(p,n):
 return np.frombuffer(cmd('ffmpeg','-v','error','-ss',str(n/24),'-i',p,'-frames:v','1','-pix_fmt','yuv420p','-f','rawvideo','-'),np.uint8)[:1280*640].astype('int16')
for line in Path('SHA256SUMS').read_text().splitlines():
 sha,f=line.split()
 assert digest(site/f)==sha
assert digest(site/'index.html')==digest(Path('index.html'))
qa={};cuts={};frames={}
cfg=json.loads(Path('profile.json').read_text())
for k,seconds,shot_ids,origin in [('a',16,[0],0),('b',18,list(range(1,7)),384)]:
 p=site/(k+'.mp4')
 streams=json.loads(cmd('ffprobe','-v','error','-show_streams','-of','json',p))['streams']
 assert len(streams)==(1 if k=='a' else 2)
 v=streams[0]
 assert (v['width'],v['height'],v['codec_tag_string'],v['pix_fmt'],v['avg_frame_rate'],v['color_space'])==(1280,640,'avc1','yuv420p','24/1','bt709')
 assert int(v['nb_frames'])==seconds*24 and float(v['duration'])==seconds
 times=json.loads(cmd('ffprobe','-v','error','-select_streams','v','-show_frames','-show_entries','frame=best_effort_timestamp_time,key_frame','-of','json',p))['frames']
 assert len(times)==seconds*24
 assert all(abs(float(rec['best_effort_timestamp_time'])-i/24)<1e-6 for i,rec in enumerate(times))
 raw=p.read_bytes()
 assert 0<raw.find(b'moov')<raw.find(b'mdat')
 qa[k]={'bytes':len(raw),'sha256':digest(p),'moov_before_mdat':True,'timestamps_24Hz':True,'stream':{field:v[field] for field in ['width','height','avg_frame_rate','nb_frames','duration','codec_name','profile','level','pix_fmt','color_space','bit_rate']}}
 keys=[j for j,e in enumerate(times) if e['key_frame']]
 assert max(np.diff(keys+[seconds*24]))<=24
 qa[k]['keyframes']=keys
 n=1280*640
 means=[];changes=[];decoded={}
 shotlist={i:tuple(q-origin for q in cfg['cuts'][i]) for i in shot_ids}
 select={f for a,b in shotlist.values() for f in (a,(a+b)//2,b)}
 with sp.Popen(['ffmpeg','-v','error','-xerror','-i',p,'-an','-f','rawvideo','-pix_fmt','yuv420p','-'],stdout=sp.PIPE) as ff:
  for j in range(len(times)):
   frame=np.frombuffer(ff.stdout.read(n*3//2),np.uint8)
   assert len(frame)==n*3//2
   y=frame[:n].astype('int16')
   means.append(y.mean())
   if j:changes.append(abs(y-prev).mean())
   if j in select:decoded[j]=y
   prev=y
  assert not ff.stdout.read() and ff.wait()==0
 assert min(means)>20 and min(changes)>0
 frames[k]={'decoded':len(times),'limited_luma_mean_range':[round(float(q),3) for q in (min(means),max(means))],'min_consecutive_luma_MAE':round(float(min(changes)),4),'black_frames':0,'exact_repeats':0}
 for i,(start,end) in shotlist.items():
  assert start in keys
  master=d/f'shot{i}.mp4'
  rec={'master_sha256':digest(master),'file':k,'start':start,'end':end}
  if start:rec['boundary_luma_MAE']=round(float(changes[start-1]),3)
  rec['master_luma_MAE']={}
  for j in (start,(start+end)//2,end):
   err=float(abs(keyframe(master,j-start)-decoded[j]).mean())
   assert err<9,(i,j,err)
   rec['master_luma_MAE'][str(j)]=round(err,4)
  cuts[i]=rec
 picks='+'.join('eq(n,'+str(j)+')' for j in sorted(select))
 vf=f"select='{picks}',scale=384:192:flags=lanczos,tile=3x{len(shot_ids)}:padding=3:color=0x101313"
 cmd('ffmpeg','-v','error','-y','-i',p,'-vf',vf,'-frames:v','1','-q:v','2',root/(k+'-cuts.jpg'))
 print(k,frames[k],flush=True)
out('decode',qa);out('cuts',cuts);out('frames',frames)
a=streams[1]
assert a['codec_name']=='aac' and a['sample_rate']=='48000' and a['channels']==2 and float(a['duration'])==18
samples=np.frombuffer(cmd('ffmpeg','-xerror','-v','error','-i',p,'-vn','-f','f32le','-'),'<f4').reshape(-1,2)
assert len(samples)>=18*48000 and np.isfinite(samples).all()
def rms(t,u):
 x=samples[round(t*48000):round(u*48000)]
 return round(float(10*np.log10(np.mean(x*x)+1e-12)),2)
log=sp.run(['ffmpeg','-nostdin','-hide_banner','-i',p,'-vn','-af','loudnorm=print_format=json','-f','null','-'],capture_output=True,text=True,check=True).stderr
loud=json.loads(log[log.rindex('{'):log.rindex('}')+1])
assert -25<float(loud['input_i'])<-10 and float(loud['input_tp'])<-.3
sounds={str(t)+'-'+str(u):rms(t,u) for t,u in [(0,3),(3,6),(6,9),(9,13),(13,15.74),(15.5,15.74),(15.82,16.19),(16.27,16.7),(16,18)]}
assert sounds['15.5-15.74']-sounds['15.82-16.19']>15
out('audio',{'a':'silent, no audio stream','b':{'format':'AAC','channels':2,'sample_rate':48000,'duration':18,'lufs':float(loud['input_i']),'dBTP':float(loud['input_tp']),'rms_dBFS_by_seconds':sounds,'synthesis':digest(Path('sound.py')),'source_waveform':digest(d/'track.wav')}})
out('build',{'executable_and_headers':json.loads((d/'build.json').read_text()),'shot3_optics':json.loads((d/'optics/build.json').read_text()),'delivery_code':digest(Path('deliver.py'))})
print('AAC',loud['input_i'],loud['input_tp'],sounds)
