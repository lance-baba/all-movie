from pathlib import Path
import numpy as np,subprocess as sp,json,hashlib,re
from PIL import Image
def call(*args):
 if args[0]=='ffmpeg':
  args=[args[0],'-nostats','-threads','3','-filter_threads','2',*args[1:]]
 return sp.check_output(args,stderr=sp.STDOUT)
def save(n,v):Path('review/'+n+'.json').write_text(json.dumps(v,indent=2,ensure_ascii=False)+'\n')
codecs={};audio={};sums=[]
for name,width in [('film.mp4',640)]:
 st=json.loads(call('ffprobe','-v','error','-show_entries','stream=codec_name,nb_frames,duration,width,height,avg_frame_rate,pix_fmt,sample_rate,channels','-of','json',name))['streams']
 codecs[name]=st
 v,a=st
 assert (v['width'],v['height'],v['codec_name'],v['avg_frame_rate'],v['nb_frames'])==(width,width*9//16,'h264','24/1','4320')
 assert v['pix_fmt']=='yuv420p' and a['codec_name']=='aac' and a['channels']==2
 assert all(abs(float(s['duration'])-180)<.01 for s in st)
 assert Path(name).read_bytes().find(b'moov')<Path(name).read_bytes().find(b'mdat')
 call('ffmpeg','-v','error','-xerror','-i',name,'-f','null','-')
 sums.append(hashlib.sha256(call('ffmpeg','-v','error','-i',name,'-vn','-c:a','copy','-f','adts','-')).hexdigest())
save('decode',codecs)
for layout,filter in [('stereo',''),('mono','pan=mono|c0=0.5*c0+0.5*c1,')]:
 s=call('ffmpeg','-i','film.mp4','-af',filter+'ebur128=peak=true','-f','null','-').decode().split('Summary:')[-1]
 audio[layout]=s.strip()
 assert float(re.search(r'Peak:\s+([-0-9.]+)',s)[1])<0
audio['aac_sha256']=sums[0];save('audio',audio)
buf=call('ffmpeg','-v','error','-i','film.mp4','-vf','scale=256:144','-pix_fmt','rgb24','-f','rawvideo','-')
x=np.frombuffer(buf,np.uint8).reshape(4320,144,256,3)
sd=min(f.std() for f in x)
assert sd>8
diff=np.array([np.abs(a.astype('f')-b).mean() for a,b in zip(x[1:],x[:-1])])
cuts=json.load(open('profile.json'))['cuts']
assert cuts==[[0,4319]]
assert diff.min()>0
stats=dict(take=cuts,mean_adjacent_delta=float(diff.mean()),max_adjacent_delta=float(diff.max()),
  max_delta_frame=int(np.argmax(diff)+1),minimum_std=float(sd),duplicate_pairs=int((diff==0).sum()))
save('frames',stats);print(stats)
def sheet(ix,w,name):
 out=Image.new('RGB',(256*w,144*((len(ix)+w-1)//w)))
 for j,i in enumerate(ix):out.paste(Image.fromarray(x[i]),(256*(j%w),144*(j//w)))
 out.save('review/'+name+'.jpg',quality=93)
sheet([0,97,212,363,537,725,953,1252,1325,1488,1570,1760,1990,2126,2360,2616,2825,3120,3332,3550,3668,3757,4150,4294],4,'cuts')
sheet([7,14,21,29,1449,1467,1481,1507,1956,2034,2103,2197,3145,3273,3434,3541,3671,3712,3732,3754,4258,4276,4281,4289],4,'actions')
