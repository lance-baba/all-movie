"""Pack two independent mobile compatible H.264 viewing copies. No frame interpolation."""
from pathlib import Path
import os,subprocess as sp,sys,hashlib,shutil
d=Path(os.environ['D']).resolve()
site=d/'site'
site.mkdir(exist_ok=True)
def run(*args):
 sp.run(['ffmpeg','-nostdin','-loglevel','error','-y',*args],check=True,cwd=d)
def pack(k):
 if k=='a':
  src=['-i','shot0.mp4','-an']
  poster=1.625
 else:
  (d/'timeline.txt').write_text(''.join(f"file 'shot{i}.mp4'\n" for i in range(1,7)))
  src=['-f','concat','-safe','0','-i','timeline.txt','-i','track.wav','-map','0:v:0','-map','1:a:0','-c:a','aac','-b:a','160k','-force_key_frames','0,3,6,9,13,16']
  poster=4.208
 out=site/(k+'.mp4')
 run(*src,'-c:v','libx264','-threads','3','-preset','medium','-crf','17.5','-profile:v','high','-level:v','3.1',
     '-pix_fmt','yuv420p','-maxrate','5100k','-bufsize','7500k','-g','24','-keyint_min','12','-tag:v','avc1',
     '-color_trc','bt709','-colorspace','bt709','-color_primaries','bt709','-movflags','+faststart',out)
 run('-ss',str(poster),'-i',out,'-frames:v','1','-q:v','2',site/(k+'.jpg'))
 print(k,out.stat().st_size,'bytes',flush=True)
for op in sys.argv[1:] or ['a','b','page']:
 if op in ('a','b'):pack(op)
 elif op=='page':
  shutil.copyfile('index.html',site/'index.html')
  paths=['index.html','a.mp4','a.jpg','b.mp4','b.jpg']
  Path('SHA256SUMS').write_text(''.join(hashlib.sha256((site/p).read_bytes()).hexdigest()+'  '+p+'\n' for p in paths))
 else:raise ValueError(op)
