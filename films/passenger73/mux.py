import os,subprocess as sp,shutil
from pathlib import Path
d=Path(os.environ['D']).resolve()
site=d/'site'
site.mkdir(exist_ok=True)
def run(*args):
 sp.run(['ffmpeg','-nostdin','-v','error','-y',*args],cwd=d,check=True)
def finish(name,*video,start=0,length=180):
 run(*video,'-ss',str(start),'-t',str(length),'-i','mix.wav','-map','0:v:0','-map','1:a:0','-c:v','copy','-bsf:v','setts=pts=PTS:dts=DTS:duration=512','-af','aresample=48000','-c:a','aac','-b:a','128k','-movflags','+faststart','-t',str(length),site/name)
for key,name in [('small','lite.mp4'),('main','passenger73.mp4')]:
 (d/'list.txt').write_text(''.join(f"file '{key}{i}.mp4'\nduration 30.000000\n" for i in range(6)))
 finish(name,'-f','concat','-safe','1','-i','list.txt')
for i in range(6):
 finish(f'p{i+1}.mp4','-i',f'small{i}.mp4',start=30*i,length=30)
run('-ss','9','-i','master0.mp4','-frames:v','1','-q:v','2',site/'poster.jpg')
shutil.copyfile('index.html',site/'index.html')
