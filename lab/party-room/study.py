"""One-off art comparison. Cache is the approved master render directory."""
import os,sys,shutil,subprocess as sp,hashlib,json
from pathlib import Path
lab=Path(__file__).resolve().parent
root=lab.parents[1]
film=root/'films/just-one-final'
cache=Path(os.environ['MASTER']).resolve()
out=Path(os.environ['D']).resolve()
if out == cache or out in cache.parents or cache in out.parents:
 raise ValueError('Keep the experiment cache separate from the master')
frames={56:3.4,175:4.0,300:3.6,420:1.5}
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def generate(v):
 d=out/v
 stage=d/'stage'
 for folder in (stage,d/'frames',lab/'shots'):folder.mkdir(exist_ok=True,parents=True)
 for f in ('letters','speech','tracer.h'):shutil.copy(cache/f,d/f)
 assert digest(d/'tracer.h')==json.loads((root/'lib/cinema/core.json').read_text())['tracer']
 src={p.name:p.read_text() for p in film.iterdir() if p.suffix in ('.cpp','.h')}
 if v=='A':
  for i in frames:
   for ext in ('ppm','pgm'):
    f=f'{i:03d}.{ext}'
    shutil.copy(cache/'frames'/f,d/'frames'/f)
 else:
  a=src['interior.h']
  if v=='B':
   src['interior.h']=a[:a.index(' V xi(')]+a[a.index(' F=prev;',a.index(' V xi(')):]
   src['decor.h']=src['decor.h'].split(' // silk wedding knot')[0]+'}\n'
  else:
   src['interior.h']=a[:a.index('void room(')]+(lab/'modern.h').read_text()+'\n'+a[a.index(' // Outside:'):a.index(' drape(-2.4')]+ ' modern();\n}\n'
   src['main.cpp']=src['main.cpp'].replace('action();camera();','action();details();camera();')
   src['action.cpp']+='\n'+(lab/'props.h').read_text()
  for name,data in src.items():(d/name).write_text(data)
  def run(*args):sp.run(args,check=True,cwd=stage)
  run('g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-w','-I'+str(d),'-I'+str(root/'lib/cinema'),'-I'+str(root/'lab/daylight'),d/'main.cpp','-l:libembree4.so.4','-o',d/'movie')
  run('../movie')
  run('node',root/'lib/cinema/bake.mjs')
  run('../movie','1080',*map(str,frames))
 # Render the approved colour treatment without subtitles for every tile.
 os.environ['D']=str(d)
 os.chdir(film)
 cut=(film/'cut.py').read_text()
 if v!='A':
  cut=cut.replace('small = (w//4,h//4)','small = (w//2,h//2)').replace('MinFilter(5)','MinFilter(9)').replace('GaussianBlur(2))','GaussianBlur(4))').replace('GaussianBlur(2.8)','GaussianBlur(radius[i]/2)')
 ctx={'__name__':'study','radius':frames}
 exec(compile(cut,'cut.py','exec'),ctx)
 for i in frames:ctx['read_frame'](i).save(lab/'shots'/f'{v}{i}.jpg',quality=94,subsampling=0)
 files=[d/'tracer.h',d/'speech',*sorted((d/'frames').glob('*.ppm'))]
 if v!='A':files+=[stage/'mesh.bin',stage/'volume.bin']
 manifest={str(p.relative_to(d)):digest(p) for p in files}
 manifest.update({f'{v}{i}.jpg':digest(lab/'shots'/f'{v}{i}.jpg') for i in frames})
 (lab/f'{v}.json').write_text(json.dumps(manifest,indent=2)+'\n')
for v in (sys.argv[1:] or 'ABC'):generate(v)
