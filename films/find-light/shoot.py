"""Build six still proofs or, after the art gate, a separate motion preview."""
from pathlib import Path
import hashlib,subprocess as sp,os,sys,json
from PIL import Image
d=Path(os.environ['D']).resolve()
root=Path.cwd()
base=(root/'../../lab/sunroom-detail').resolve()
def run(*args,wd=root):sp.run([str(a) for a in args],cwd=wd,check=True)
gate=root/'../../skills/cinematic/gate.py'
run('python',gate,base,'stills')
stills=sys.argv[1:]==['stills']
if not stills:
 assert sys.argv[1:]==['preview']
 run('python',gate,'.','plan')
(d/'3').mkdir(exist_ok=True,parents=True)
(d/'frames').mkdir(exist_ok=True)
pin=json.loads((base/'review/render.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
if not (d/'tracer.h').exists() or not (d/'3/volume.bin').exists():
 run('python','../../lib/cinema/build.py',wd=base)
 run(d/'lens',3,wd=d/'3')
 run('node',root/'../../lib/cinema/bake.mjs',wd=d/'3')
assert sha(d/'tracer.h')==pin['tracer']
assert sha(d/'3/volume.bin')==pin['sets']['sunroom']['volume.bin']
run('g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-w','-I'+str(d),'-I../../lib/cinema','-I../../lab/daylight','main.cpp','-l:libembree4.so.4','-o',d/'movie')
keys=[2,28,53,90,109,134]
run(d/'movie',*(keys if stills else range(144)),wd=d/'3')
if stills:
 for k in keys:run('convert',d/f'frames/{k:03d}.ppm','-quality',95,f'{k:03d}.jpg')
else:
 from PIL import ImageFont,ImageDraw
 font=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc',16,index=2)
 for i in range(144):
  frame=Image.open(d/f'frames/{i:03d}.ppm')
  assert frame.size==(270,480)
  for a,b,line in [(0,14,'我手机呢？'),(15,41,'沙发底下也没有啊。'),(44,64,'小助手，帮我找下手机。'),(70,85,'正在为你响铃。'),(127,135,'哦。')]:
   if a<=i<=b:ImageDraw.Draw(frame).text((135,393),line,font=font,anchor='mm',fill='white',stroke_width=2,stroke_fill='#181619')
  frame.save(d/f'frames/{i:03d}.png')
 run('ffmpeg','-y','-v','error','-framerate',12,'-i',d/'frames/%03d.png','-i','audition.m4a','-c:a','copy','-c:v','libx264','-crf',19,'-pix_fmt','yuv420p','-movflags','+faststart','film.mp4')
 run('ffmpeg','-v','error','-xerror','-i','film.mp4','-f','null','-')
