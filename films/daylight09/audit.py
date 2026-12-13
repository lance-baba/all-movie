"""Decode the release file and sample it, not the uncompressed master."""
import io,os,json,subprocess as sp
from pathlib import Path
import numpy as np
from PIL import Image
D=Path(os.getenv('D','/tmp/d9')).resolve()
site=D/'site'
review=Path('review')
p=site/'daylight.mp4'
streams=json.loads(sp.check_output(['ffprobe','-loglevel','error','-show_streams','-of','json',p]))['streams']
v,=streams
assert [v[k] for k in ('width','height','r_frame_rate','nb_frames','pix_fmt','codec_type','color_space')]==[1280,640,'24/1','360','yuv420p','video','bt709']
assert float(v['duration'])==15
data=p.read_bytes()
assert 0<data.find(b'moov')<data.find(b'mdat')
def decode(*args):
 return sp.check_output(['ffmpeg','-threads','3','-loglevel','error','-xerror','-i',p,*args,'-'])
frames=np.frombuffer(decode('-vf','scale=256:128','-pix_fmt','gray','-f','rawvideo'),np.uint8).astype('f').reshape(360,128,256)
delta=np.abs(np.diff(frames,axis=0)).mean(axis=(1,2))
actual=np.sort(np.argsort(delta)[-2:])+1
assert list(actual)==[120,240] and min(delta)>.05
lines=[f"1280x640 · 24 fps · 360 frames · 15 s · H.264 BT.709 · {len(data)} bytes · moov before mdat",
       "No audio stream by design. Full decode and frame differences passed.",
       f"Detected cuts {actual.tolist()} · minimum adjacent luma difference {min(delta):.3f}"]
for i in range(3):
 g=frames[120*i:120*i+120]
 bright=g.mean((1,2))
 assert min(bright)>28 and max(bright)<224 and g.std((1,2)).min()>20
 lines.append(f"{i+1} · Y {min(bright):.2f} to {max(bright):.2f} · max frame mean change {abs(np.diff(bright)).max():.3f}")
def shot(id):
 return Image.open(io.BytesIO(decode('-vf',f'select=eq(n\\,{id})','-frames:v','1','-vcodec','png','-f','image2pipe'))).convert('RGB')
def metrics(im):
 x=np.array(im,dtype='f')
 return np.array([np.mean(x@np.array([.2126,.7152,.0722])),np.mean(np.ptp(x,axis=2)/np.maximum(x.max(axis=2),1))*100])
def show(a):
 return '/'.join('%.2f'%r for r in a)
ref=Path(os.environ['STILLS'])
table=Image.new('RGB',(1440,720))
for i,name in enumerate(('facade','lake','corner')):
 still=Image.open(ref/(name+'.jpg')).resize((1280,640),Image.Resampling.LANCZOS)
 still.save(site/f'still{i}.webp',quality=92)
 for k,f in enumerate((0,60,119)):
  im=shot(120*i+f)
  table.paste(im.resize((480,240)),(k*480,i*240))
  if f==60:
   im.save(site/f'shot{i}.webp',quality=92)
   lines.append(f"{name} · still vs decoded midpoint · Y/HSV S percent {show(metrics(still))} vs {show(metrics(im))}")
table.save(review/'frames.webp',quality=94)
(review/'technical.txt').write_text('\n'.join(lines)+'\n')
print(*lines,sep='\n')
# Confirm that every standalone loop decodes to the exact same frames.
def md5(movie):
 text=sp.check_output(['ffmpeg','-v','error','-xerror','-threads','2','-i',movie,'-f','framemd5','-']).decode()
 return [r.split(',')[-1].strip() for r in text.splitlines() if r and not r.startswith('#')]
master=md5(p)
for i in range(3):
 loop=site/f'loop{i}.mp4'
 assert md5(loop)==master[i*120:i*120+120]
 assert loop.read_bytes().index(b'moov')<loop.read_bytes().index(b'mdat')
with (review/'technical.txt').open('a') as f:
 print('All three loops match the decoded master frame for frame. Fast start on all MP4s.',file=f)
