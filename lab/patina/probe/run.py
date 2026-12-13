"""Run from lab/patina with D pointing at the scratch directory used in shoot.py."""
import hashlib,json,os,sys,subprocess as sp
from pathlib import Path

d=Path(os.environ['D']).resolve()
repo=Path('../..').resolve()
cfg=json.load(open('profile.json'))
film=repo/'films/daylight09'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
pin=json.loads((repo/'lib/cinema/core.json').read_text())
for key,digest in pin['files'].items():
 if sha(repo/key)!=digest:raise ValueError(key)
assert sha(d/'tracer.h')==pin['tracer']
rig=(film/'rig.h').read_text()
(d/'rigtypes.h').write_text(rig[:rig.index('Rig camera(')]+rig[rig.index('struct Pixel'):])
code=(film/'resolve.cpp').read_text()
(d/'combine.h').write_text(code[code.index('constexpr int W='):code.index('int main(')])
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',
        '-I'+str(d),'-I'+str(repo/'lib/cinema'),'-I'+str(repo/'lab/daylight'),
        'probe/diagnose.cpp','-l:libembree4.so.4','-o',d/'probe'],check=True)
for name in sys.argv[1:] or cfg['sets']:
 i=cfg['sets'][name]
 wd=d/str(i)
 data=json.load(open('review/render.json'))
 assert sha(d/'letters')==data['letters']
 for f in ['mesh.bin','volume.bin','volume.cfg','hero.ppm']:
  assert sha(wd/f)==data['sets'][name][f.split('.')[0] if f.endswith('ppm') else f]
 for sub in ['raw','rgb']:(wd/sub).mkdir(exist_ok=True)
 sp.run([d/'probe',str(i)],cwd=wd,check=True)
 sp.run(['ffmpeg','-v','error','-y','-framerate','24','-start_number',str(120*i),'-i','rgb/%03d.ppm',
         '-frames:v','60','-vf','scale=out_color_matrix=bt709,format=yuv420p',
         '-c:v','libx264','-threads','4','-profile:v','high','-level:v','3.1','-preset','fast','-crf','16',
         '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',
         d/'site'/(name+'.mp4')],cwd=wd,check=True)
