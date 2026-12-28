from pathlib import Path
import numpy as np,subprocess as sp,json,hashlib,re
from PIL import Image
def call(*args):return sp.check_output(args,stderr=sp.STDOUT)
def save(n,v):Path('review/'+n+'.json').write_text(json.dumps(v,indent=2,ensure_ascii=False)+'\n')
codecs={};audio={};sums=[]
for name,width in [('film.mp4',960)]:
 st=json.loads(call('ffprobe','-v','error','-show_entries','stream=codec_name,nb_frames,duration,width,height,avg_frame_rate,pix_fmt,sample_rate,channels','-of','json',name))['streams']
 codecs[name]=st
 v,a=st
 assert (v['width'],v['height'],v['codec_name'],v['avg_frame_rate'],v['nb_frames'])==(width,width*9//16,'h264','24/1','1080')
 assert v['pix_fmt']=='yuv420p' and a['codec_name']=='aac' and a['channels']==2
 assert all(abs(float(s['duration'])-45)<.01 for s in st)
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
x=np.frombuffer(buf,np.uint8).reshape(1080,144,256,3)
assert x.std(axis=(1,2,3)).min()>8
diff=np.array([np.abs(a.astype('f')-b).mean() for a,b in zip(x[1:],x[:-1])])
cuts=json.load(open('profile.json'))['cuts']
assert cuts==[[0,1079]]
stats=dict(take=cuts,mean_adjacent_delta=float(diff.mean()),max_adjacent_delta=float(diff.max()),
  max_delta_frame=int(np.argmax(diff)+1),minimum_std=float(x.std(axis=(1,2,3)).min()),duplicate_pairs=int((diff==0).sum()))
save('frames',stats);print(stats)
def sheet(ix,w,name):
 out=Image.new('RGB',(256*w,144*((len(ix)+w-1)//w)))
 for j,i in enumerate(ix):out.paste(Image.fromarray(x[i]),(256*(j%w),144*(j//w)))
 out.save('review/'+name+'.jpg',quality=93)
sheet([0,66,132,204,267,304,366,413,464,510,552,602,646,678,704,723,788,824,876,912,958,978,1004,1079],4,'cuts')
sheet([40,59,64,70,284,293,302,308,439,450,457,487,655,671,694,708,788,814,837,850,970,979,987,999],4,'actions')
