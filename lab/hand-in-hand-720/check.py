from pathlib import Path
import numpy as np,subprocess as sp,json,hashlib,re
from PIL import Image
def call(*args):return sp.check_output(args,stderr=sp.STDOUT)
def save(n,v):Path('review/'+n+'.json').write_text(json.dumps(v,indent=2,ensure_ascii=False)+'\n')
codecs={};audio={};sums=[]
for name,width in [('film.mp4',720)]:
 st=json.loads(call('ffprobe','-v','error','-show_entries','stream=codec_name,nb_frames,duration,width,height,avg_frame_rate,pix_fmt,sample_rate,channels','-of','json',name))['streams']
 codecs[name]=st
 v,a=st
 assert (v['width'],v['height'],v['codec_name'],v['avg_frame_rate'],v['nb_frames'])==(width,width*16//9,'h264','24/1','528')
 assert v['pix_fmt']=='yuv420p' and a['codec_name']=='aac' and a['channels']==2
 assert all(abs(float(s['duration'])-22)<.01 for s in st)
 assert Path(name).read_bytes().find(b'moov')<Path(name).read_bytes().find(b'mdat')
 call('ffmpeg','-v','error','-xerror','-i',name,'-f','null','-')
 sums.append(hashlib.sha256(call('ffmpeg','-v','error','-i',name,'-vn','-c:a','copy','-f','adts','-')).hexdigest())
save('decode',codecs)
for layout,filter in [('stereo',''),('mono','pan=mono|c0=0.5*c0+0.5*c1,')]:
 s=call('ffmpeg','-i','film.mp4','-af',filter+'ebur128=peak=true','-f','null','-').decode().split('Summary:')[-1]
 audio[layout]=s.strip()
 assert float(re.search(r'Peak:\s+([-0-9.]+)',s)[1])<0
audio['aac_sha256']=sums[0];save('audio',audio)
buf=call('ffmpeg','-v','error','-i','film.mp4','-vf','scale=180:320','-pix_fmt','rgb24','-f','rawvideo','-')
x=np.frombuffer(buf,np.uint8).reshape(528,320,180,3)
assert x.std(axis=(1,2,3)).min()>8
diff=np.mean(np.abs(np.diff(x.astype('f'),axis=0)),axis=(1,2,3))
cuts=json.load(open('profile.json'))['cuts']
stats=[(a,b,float(diff[a:b].mean()))for a,b in cuts]
assert min(c for a,b,c in stats)>0
save('frames',dict(cuts=stats,minimum_std=float(x.std(axis=(1,2,3)).min()),differences=diff.tolist()))
def sheet(ix,w,name):
 out=Image.new('RGB',(180*w,320*((len(ix)+w-1)//w)))
 for j,i in enumerate(ix):out.paste(Image.fromarray(x[i]),(180*(j%w),320*(j//w)))
 out.save('review/'+name+'.jpg',quality=91)
sheet([i for a,b in cuts for i in (a,(a+b)//2,b)],3,'cuts')
sheet([0,14,34,66,90,112,136,148,162,176,184,189,192,196,206,212,218,220,223,231,239,243,248,255,261,268,281,306,340,357,364,369,375,383,394,405,420,466,486,498,507,520],6,"actions")
