"""Group all 480 decoded frames for continuity review. Each panel is 24 frames at 24 fps."""
from PIL import Image, ImageDraw
from pathlib import Path
import subprocess as sp
import numpy as np, json
p=Path('review/sequence')
p.mkdir(exist_ok=True)
a=sp.check_output(['ffmpeg','-v','error','-i','film.mp4','-vf','scale=90:160:flags=lanczos','-pix_fmt','rgb24','-f','rawvideo','-'])
raw=np.frombuffer(a,dtype='uint8').reshape((480,160,90,3))
for j in range(10):
 ims=Image.new('RGB',(8*90,6*160+28),'#132725')
 for s in range(2):
  b=24*(j*2+s)
  ImageDraw.Draw(ims).text((5,(160*3+14)*s),f'{b/24:g} s   {b:03} - {b+23:03}',fill='#f3ebdc')
  for k in range(24):
   x=Image.fromarray(raw[b+k])
   ims.paste(x,((k%8)*90,(160*3+14)*s+14+k//8*160))
 ims.save(p/f'{2*j:02}.jpg',quality=93)
# Short automatic checks complement the image sequence.
f=json.loads(Path('review/frames.json').read_text())
cuts=[x[0] for x in f['cuts'][1:]]
d=np.array(f['differences'])
stats=dict(cut_frames=cuts,cut_differences=d[np.array(cuts)-1].round(4).tolist(),exact_repeats=(np.where(d==0)[0]+1).tolist(),peak_within_shots=[])
for a,b,_ in f['cuts']:
 stats['peak_within_shots'].append([int(a),int(b),int(a+np.argmax(d[a:b])+1),round(float(d[a:b].max()),4)])
print(stats)
Path('review/change.json').write_text(json.dumps(stats,indent=2)+'\n')
