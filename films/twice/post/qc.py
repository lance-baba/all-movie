"""Check final bytes and extract first, middle and last of every shot."""
import subprocess as sp, numpy as np, json,os,hashlib,re
from PIL import Image,ImageDraw
from pathlib import Path
D=Path(os.environ['D'])
out=Path('review')
def write(name,data): (out/name).write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
site=D/'site'
Path('SHA256SUMS').write_text(''.join(f'{sha(p)}  {p.name}\n' for p in sorted(site.iterdir())))
cuts=json.load(open('profile.json'))['cuts']
decode={};audio={}
for file in ('lite.mp4','twice.mp4'):
 p=site/file
 blob=p.read_bytes()
 assert 0<blob.index(b'moov')<blob.index(b'mdat')
 raw=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','format=duration,size:stream=codec_name,width,height,pix_fmt,color_space,avg_frame_rate,nb_frames,duration,start_time,sample_rate,channels','-of','json',p]))
 v,a=raw['streams']
 assert v['codec_name']=='h264' and v['pix_fmt']=='yuv420p' and a['codec_name']=='aac' and a['channels']==2
 assert int(v['nb_frames'])==1080 and v['avg_frame_rate']=='24/1' and float(v['duration'])==float(a['duration'])==45
 log=sp.run(['ffmpeg','-nostdin','-xerror','-i',p,'-vf','blackdetect=d=.07:pix_th=.02:pic_th=.996','-af','ebur128=peak=true:framelog=verbose','-f','null','-'],check=True,capture_output=True,text=True).stderr
 black=re.findall('black_start:([0-9.]+) black_end:([0-9.]+)',log)
 assert all(float(x)>44 for x,y in black)
 decode[file]=dict(sha256=sha(p),faststart=True,media=raw,black=black,full_decode=True)
 print(file,black,log.split('Summary:')[-1][:420])
 audio[file]=log.split('Summary:')[-1].split('[out#')[0].strip()
 assert float(re.search(r'Peak:\s*([-+.0-9]+)',audio[file])[1])<0
write('decode.json',decode)
sound=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',p,'-ac','1','-ar','48000','-f','f32le','-']),dtype='<f4')
def rmsdb(f):
 x=sound[2000*f:2000*(f+1)]
 return round(float(10*np.log10(np.mean(x*x)+1e-12)),2)
curve=np.loadtxt(D/'beats')
audio['knocks']=[]
for f in (6,27,51,438,459,483,891,936):
 before,hit=rmsdb(f-1),rmsdb(f)
 audio['knocks'].append(dict(frame=f,seconds=f/24,before=before,hit=hit,swing=round(float(curve[f]),4)))
 assert hit>before and curve[f]>.45
print(audio['knocks'])
write('audio.json',audio)
frames=sorted({f for a,b in cuts for f in [a,(a+b)//2,b]})
proc=sp.Popen(['ffmpeg','-v','error','-i',p,'-vf','scale=480:240:flags=lanczos','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE)
prev=None;deltas=[];stats={}
for i in range(1080):
 buf=proc.stdout.read(480*240*3)
 im=Image.frombytes('RGB',(480,240),buf)
 gray=np.array(im.convert('L'),dtype='float32')
 if prev is not None:deltas.append(float(abs(gray-prev).mean()))
 prev=gray
 if i in frames:
  stats[i]=dict(luma=round(float(gray.mean()),2),rgb_sha=hashlib.sha256(buf).hexdigest())
  j=frames.index(i)%12
  if j==0:panel=Image.new('RGB',(1440,1040),'#131719')
  x,y=(j%3)*480,(j//3)*260
  panel.paste(im,(x,y))
  ImageDraw.Draw(panel).text((x+10,y+242),f'F{i:04}   {i/24:06.3f} s',fill='#edc891')
  if j==11:panel.save(out/f'panel-{i}.jpg',quality=92)
assert not proc.stdout.read(1) and proc.wait()==0
write('frames.json',dict(samples=stats,identical_small_luma=[i+1 for i,x in enumerate(deltas) if x==0]))
write('cuts.json',[dict(first=a,last=b,change_in=round(deltas[a-1],3) if a else None,largest_inside=round(max(deltas[a:b]),3),where=a+1+int(np.argmax(deltas[a:b]))) for a,b in cuts])
