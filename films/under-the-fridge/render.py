"""Stream a clean camera negative. Preserve each frame number and all lens metadata."""
import os, subprocess as sp
from pathlib import Path
b=Path(os.environ['B']).resolve()
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
env=dict(os.environ,MOVIE_PIPE='1',PUPIL='2',SPP='3',WIDTH='960')
first=int(env.get("FIRST",0));stop=int(env.get("STOP",1080))
env['OMP_NUM_THREADS']='4'
with sp.Popen([b/'film',*map(str,range(first,stop))],env=env,cwd=b,stdout=sp.PIPE) as engine:
   sp.run(['ffmpeg','-hide_banner','-loglevel','error','-y','-f','image2pipe','-framerate','24','-vcodec','ppm','-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709,format=yuv444p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-c:v','libx264','-threads','2','-preset','veryfast','-crf','11','-g','48','-movflags','+frag_keyframe+empty_moov',b/(env.get('TAKE','negative')+'.mp4')],stdin=engine.stdout,check=True)
   engine.stdout.close()
   assert engine.wait()==0
