from pathlib import Path
import json,numpy as np,subprocess as sp,os,sys
from PIL import Image
d=Path(os.environ['D'])
cuts=json.loads(Path('profile.json').read_text())['cuts']
for i in range(int(sys.argv[1]),int(sys.argv[2])):
 seq=[t-720*i for a,b in cuts if a//720==i for t in (a,(a+b)//2,b)]
 vf='select='+'+'.join(f'eq(n\\,{n})' for n in seq)+',scale=384:192'
 a=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-threads','2','-i',d/f'main{i}.mp4','-vf',vf,'-threads','1','-fps_mode','passthrough','-pix_fmt','rgb24','-f','rawvideo','-']),np.uint8).reshape(len(seq)//3,3,192,384,3)
 img=Image.fromarray(a.transpose(0,2,1,3,4).reshape(-1,1152,3))
 img.save(f'review/chapter{i+1}.webp',quality=91)
 img.resize((750,len(seq)//3*125)).save(d/f'check{i+1}.jpg',quality=93)
