"""Decode all frames, compare actual contact shots & title timing, inspect mix and lip dynamics."""
import sys,json,re,subprocess as sp,hashlib
from pathlib import Path
from PIL import Image,ImageDraw
import numpy as np
def save(n,x):Path('review/'+n+'.json').write_text(json.dumps(x,ensure_ascii=False,indent=2)+'\n')
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
film='film.mp4'
old=Path('../sofa-hd/sofa-720.mp4')
def probe(f,query):
    return json.loads(sp.check_output(['ffprobe','-v','error','-show_entries',query,'-of','json',f]))
meta=probe(film,'stream=codec_name,profile,width,height,duration,r_frame_rate,nb_frames,pix_fmt,sample_rate,channels,start_time:format_tags=comment,title')
v,a=meta['streams']
assert v['codec_name']=='h264' and (v['width'],v['height'],v['pix_fmt'],v['r_frame_rate'],int(v['nb_frames']))==(720,1280,'yuv420p','12/1',720)
assert a['codec_name']=='aac' and int(a['sample_rate'])==48000 and a['channels']==2
assert all(float(x['duration'])==60 and float(x['start_time'])==0 for x in (v,a))
meta['size']=Path(film).stat().st_size
data=Path(film).read_bytes()
assert data.index(b'moov')<data.index(b'mdat')
meta['fast_start']=True
assert 'CC BY 4.0' in meta['format']['tags']['comment']
save('decode',meta)
src=json.loads(Path('review/render.json').read_text())
assert sha(old)==src['original'] and sha(film)==src['master']
def hash_aac(f):
    return sp.check_output(['ffmpeg','-loglevel','error','-i',f,'-map','0:a','-c:a','copy','-f','hash','-hash','sha256','-']).decode().strip()
def levels(p):
    x=sp.run(['ffmpeg','-nostats','-i',p,'-vn','-af','ebur128=peak=true','-f','null','-'],capture_output=True,check=True).stderr.decode().split('Integrated loudness:')[-1]
    return [float(re.search(k+r':\s*(-?[\d.]+)',x)[1]) for k in ('I','Peak')]
aac=hash_aac(film)
if len(sys.argv)>1:
    assert sha(sys.argv[1])==src['mix'] and aac==hash_aac(sys.argv[1])
audio=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-xerror','-i',film,'-vn','-ac','2','-f','f32le','-']),'<f').reshape(-1,2)
assert 0<=len(audio)-2880000<1024
mono=audio[:2880000].mean(axis=1)
levels_db=levels(film)
assert -17<=levels_db[0]<=-15 and levels_db[1]<=-1.3
lips=np.fromfile('mouth.f32','<f').reshape(720,6)
assert np.array_equal(lips[:,3:],np.fromfile('body.f32','<f').reshape(720,3))
vo=json.loads(Path('review/voice.json').read_text())
assert len(vo)==19 and Path('zh.srt').read_bytes()==Path('../sofa-hd/minute/zh.srt').read_bytes()
windows=[];delays=[];dblevels=[];starts=[]
for line in vo:
    l,r=line['window']
    s,e=line['start'],line['end']
    assert abs(l-s)<.12 and abs(r-e)<.16 and 0<=s<e<60 and (not windows or s>windows[-1][1]+.20),line
    windows.append((s,e))
    db=round(float(10*np.log10((mono[round(s*48000):round(e*48000)]**2).mean())),2)
    dblevels.append(db)
    assert -26<db<-12,(line,db)
    current=np.arange(720)/12+.04
    opening=lips[:,{'小周':0,'妻子':1,'邻居':2}[line['role']]]
    active=current[(opening>.065)&(current>l-.1)&(current<r+.1)]
    assert len(active)>=4
    starts.append(round(float(active[0]-s),3))
    delays.extend([abs(float(active[0]-s)),abs(float(active[-1]-e))])
assert max(abs(u) for u in starts)<.17
save('audio',dict(mix_hash=aac,dialogue_rms=dblevels,measured_LUFS=levels_db[0],true_peak=levels_db[1],sample_rate=48000,decoded_with_aac_padding=len(audio),max_opening_offset_seconds=max(abs(u) for u in starts),onset_offsets=starts,largest_end_or_start_offset_seconds=round(max(delays),3),mono_correlation=round(float(np.corrcoef(audio.T)[0,1]),4)))
print('Confirmed master AAC and all lines',levels_db,'onset offsets',starts,flush=True)
cuts=json.loads(Path('profile.json').read_text())['cuts']
assert len(cuts)==26
timestamps={round((x+y)*6):i for i,(x,y) in enumerate(windows)}
poses={k:i for i,k in enumerate([i for a,b in cuts for i in (a,(a+b)//2,b)])}
assert len(poses)==78
boards=Image.new('RGB',(144*6,272*13),'#162122')
speech=Image.new('RGB',(144*7,272*3),'#162122')
def tile(dst,im,num,n,i):
    x=144*(num%n);y=272*(num//n)
    dst.paste(im,(x,y))
    ImageDraw.Draw(dst).text((x+5,y+256),f'{i:03}     {i/12:05.2f}',fill='#f4c971')
ff=lambda f:['ffmpeg','-v','error','-xerror','-threads','2','-i',f,'-an','-vf','scale=360:640:flags=area','-pix_fmt','rgb24','-f','rawvideo','-']
keep={i for a,b,re in src['ranges'] if not re for i in range(a,b+1)}
fids=[];means=[];std=[];differences=[];subs=[];previous=None;temporal=[];original=[]
with sp.Popen(ff(film),stdout=sp.PIPE) as p,sp.Popen(ff(old),stdout=sp.PIPE) as q:
    for i in range(720):
        frame,ref=[np.frombuffer(d.stdout.read(360*640*3),np.uint8).reshape(640,360,3) for d in (p,q)]
        if i in keep:assert np.array_equal(frame,ref),('changed insert',i)
        y=frame.astype('f').mean(axis=2)
        means.append(float(y.mean()));std.append(float(y.std()))
        if previous is not None:temporal.append(float(abs(y-previous).mean()))
        previous=y
        differences.append(float(np.mean(abs(frame.astype('f')-ref))))
        subs.append(float(np.mean(abs(frame[533:594].astype('f')-ref[533:594]))))
        if i in poses or i in timestamps:
            sm=Image.fromarray(frame).resize((144,256),Image.Resampling.LANCZOS)
            if i in timestamps:tile(speech,sm,timestamps[i],7,i)
            if i in poses:tile(boards,sm,poses[i],6,i)
        if i==171: print('Verified extractor and first scene',flush=True)
    assert not p.stdout.read(1) and not q.stdout.read(1)
    assert p.wait()==q.wait()==0
assert min(means)>22 and min(std)>6 and min(temporal)>.005
print('Comparisons',len(keep),'exact copied frames',max(differences),max(subs),'peak diff frame',int(np.argmax(differences)),flush=True)
assert max(differences)<7 and max(subs)<10
speech.save('review/dialogue.jpg',quality=87)
boards.save('review/frames.jpg',quality=82)
save('frames',dict(frame_count=720,shots=len(cuts),original_inserts=len(keep),recomputed=720-len(keep),sampled=len(poses),mean_range=[min(means),max(means)],minimum_std=min(std),consecutive_mad_min=min(temporal),max_mean_abs_change=max(differences),mean_abs_change=float(np.mean(differences)),max_subtitle_band_difference=max(subs),cut_positions=[{'frame':a,'end':b,'delta':temporal[a-1] if a else 0.0} for a,b in cuts]))
print('Verified frames, subtitles, audio',flush=True)
