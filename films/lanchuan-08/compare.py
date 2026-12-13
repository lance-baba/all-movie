"""Read two real encodes with identical PTS. Top is original, bottom is the retake."""
from pathlib import Path
import sys,subprocess as sp,hashlib
out=Path(sys.argv[1])/'site'
old=Path(sys.argv[2])
assert hashlib.sha256(old.read_bytes()).hexdigest()=='bb5c26a0985c1e25cd8095de47ed7efe922251ac2d6311a6775e084d3e322120'
def run(*args):
 sp.run(['ffmpeg','-v','error','-y','-threads','2',*args],check=True)
def audio(path):
 return sp.check_output(['ffmpeg','-loglevel','error','-i',path,'-vn','-c:a','copy','-f','adts','-'])
now=out/'lanchuan.mp4'
assert audio(old)==audio(now),'soundtrack changed'
for key,path in [('old',old),('new',now)]:
 run('-i',path,'-an','-vf',r'select=eq(mod(n\,72)\,36),scale=960:480','-fps_mode','vfr','-c:v','libwebp','-quality','91','-start_number','0',out/(key+'%d.webp'))
def label(name):
 return "scale=816:408,drawtext=font='DejaVu Sans':text='"+name+"':fontcolor=white:fontsize=16:box=1:boxcolor=black@0.62:boxborderw=6:x=18:y=16"
run('-i',old,'-i',now,'-filter_complex','[0:v]'+label('01   ORIGINAL')+'[x];[1:v]'+label('02   LIGHTFIELD 08')+'[y];[x][y]vstack[v]','-map','[v]','-map','1:a','-c:a','copy','-c:v','libx264','-threads','3','-pix_fmt','yuv420p','-crf','22','-preset','fast','-g','48','-movflags','+faststart',out/'compare.mp4')
