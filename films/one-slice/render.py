"""One 180 second take at 24 fps. No skips, optical retiming or generated holds."""
import os, subprocess as sp
from pathlib import Path
b=Path(os.environ['B']).resolve()
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
env=dict(os.environ,MOVIE_PIPE='1',PUPIL='1',SPP='2',WIDTH='640',OMP_NUM_THREADS='4')
first=int(env.get('FIRST',0));end=int(env.get('STOP',4320))
out=b/(env.get('TAKE','negative')+'.mp4')
with sp.Popen([b/'film',*map(str,range(first,end))],env=env,cwd=b,stdout=sp.PIPE) as engine:
 sp.run(['ffmpeg','-hide_banner','-loglevel','error','-y','-f','image2pipe','-framerate','24','-vcodec','ppm','-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-c:v','libx264','-threads','2','-preset','veryfast','-crf','13','-g','48','-movflags','+frag_keyframe+empty_moov',out],stdin=engine.stdout,check=True)
 engine.stdout.close()
 assert engine.wait()==0
