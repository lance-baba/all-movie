from pathlib import Path as P
import hashlib,json,subprocess as sp,sys,numpy as np
d=P(sys.argv[1]);r=P(__file__).resolve().parent
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(name,obj):(r/name).write_text(json.dumps(obj,indent=2,ensure_ascii=False)+'\n')
def load(p):return json.loads(p.read_text())
file=r.parent/'delivery/rain.mp4'
plan=load(r.parent/'profile.json')
streams=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',file]))['streams']
v,a=streams
assert v['codec_name']=='h264' and v['pix_fmt']=='yuv420p' and v['avg_frame_rate']=='24/1' and v['nb_frames']=='720' and a['codec_name']=='aac' and all(abs(float(q['duration'])-30)<.04 for q in streams)
save('decode.json',dict(streams=streams,sha256=sha(file),bytes=file.stat().st_size))
audio=sp.run(['ffmpeg','-hide_banner','-nostats','-xerror','-i',file,'-af','ebur128=peak=true','-f','null','-'],stderr=sp.PIPE,check=True).stderr.decode()
(r/'audio.txt').write_text(audio.split('Summary:')[-1].rstrip()+'\n')
print(audio.split('Summary:')[-1].rstrip()+'\n')
data=sp.check_output(['ffmpeg','-nostdin','-v','error','-xerror','-i',file,'-vf','scale=320:160,format=gray','-f','rawvideo','-'])
y=np.frombuffer(data,dtype='uint8').reshape(720,160,320)
dif=np.abs(y[1:].astype('int16')-y[:-1]).mean((1,2));avg=y.mean((1,2))
assert min(avg)>10 and max(avg)<230 and min(dif)>0
shots=[]
for i,(a,b) in enumerate(plan['cuts']):
 changes=dif[a:b]
 shots.append(dict(id=i,first=a,last=b,cut_delta=float(dif[a-1]) if a else None,take=sha(d/'takes'/f'{i}.mp4'),min=float(min(changes)),max=float(max(changes)),max_frame=int(np.argmax(changes))+a+1,median=float(np.median(changes))))
 print(i,round(float(max(changes)),2),shots[-1]['max_frame'])
save('cuts.json',shots);save('frames.json',dict(mean=avg.round(3).tolist(),delta=dif.round(3).tolist()))
