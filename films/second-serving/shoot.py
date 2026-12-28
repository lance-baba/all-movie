"""Render the entire take once, piping frames directly into the mobile encode."""
from pathlib import Path
import os,subprocess as sp,sys
b=Path(os.environ['B'])
verify=['python','-B','../../skills/cinematic/gate.py','.','plan']
sp.run(verify,check=True)
env=dict(os.environ,WIDTH='512',SPP='1',PUPIL='1',MOVIE_PIPE='1')
nf=6480
with open(b/'render.log','w') as log:
    with sp.Popen(['./film',*map(str,range(nf))],cwd=b,env=env,stdout=sp.PIPE,stderr=log) as video:
        sp.run(['ffmpeg','-v','error','-y','-framerate','12','-f','image2pipe','-vcodec','ppm','-i','pipe:0','-vf','scale=640:360:flags=lanczos,subtitles=zh.srt:force_style=\'Fontname=Noto Sans CJK SC,Fontsize=15,Outline=1,Shadow=0.4,MarginV=11\'','-c:v','libx264','-preset','veryfast','-threads','2','-g','24','-crf','17','-pix_fmt','yuv420p',b/'picture.mp4'],stdin=video.stdout,check=True)
        assert video.wait()==0
