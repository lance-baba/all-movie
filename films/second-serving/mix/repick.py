"""Replace only the revised lines and their mouth keys at the same camera times."""
from pathlib import Path
import os,subprocess as sp
import numpy as np
b=Path(os.environ['B'])
before=np.fromfile(b/'first.mouth','<f4').reshape(6480,4)
current=np.fromfile(b/'mouth','<f4').reshape(6480,4)
matches=np.flatnonzero((before!=current).any(1))
lo,hi=436*12,472*12
assert matches.min()>=lo and matches.max()<hi
sp.run(['python','-B','../../skills/cinematic/gate.py','.','plan'],check=True)
env=dict(os.environ,WIDTH='512',SPP='1',PUPIL='1',MOVIE_PIPE='1',OMP_NUM_THREADS='2')
with open(b/'retake.log','w') as log:
    with sp.Popen(['./film',*map(str,range(lo,hi))],cwd=b,env=env,stdout=sp.PIPE,stderr=log) as video:
        sp.run(['ffmpeg','-v','error','-y','-framerate','12','-f','image2pipe','-vcodec','ppm','-i','pipe:0','-vf',"scale=640:360:flags=lanczos,setpts=PTS+436/TB,subtitles=zh.srt:force_style='Fontname=Noto Sans CJK SC,Fontsize=15,Outline=1,Shadow=0.4,MarginV=11',setpts=PTS-STARTPTS",'-c:v','libx264','-preset','veryfast','-threads','1','-g','24','-crf','17','-pix_fmt','yuv420p',b/'retake.mp4'],stdin=video.stdout,check=True)
        assert video.wait()==0
