from pathlib import Path
import os,subprocess as sp,shutil
from PIL import Image,ImageFilter,ImageEnhance
root=Path(__file__).resolve().parents[1]
repo=root.parents[1]
film=repo/'films/just-one-final'
d=Path(os.environ['D']).resolve()
work=d/'vertical'
stage=work/'stage'
stage.mkdir(parents=True,exist_ok=True)
(work/'frames').mkdir(exist_ok=True)
a=(film/'action.cpp').read_text()
a=a[:a.index('int colors')]+a[a.index('void pump('):]
(work/'action.cpp').write_text(a)
room=(root/'room.h').read_text().replace('else table();','')
(work/'room.h').write_text(room)
m=(film/'main.cpp').read_text()
m=m.replace('#include "interior.h"','#include "materials.h"\n#include "furniture.h"\n#include "room.h"').replace('#include "talent.h"','').replace('#include "insert.h"','')
m=m.replace('stepSize=.112','stepSize=.116').replace('#include "camera.cpp"','#include "camera.cpp"\n#include "props.h"')
m=m.replace('room(false);action();camera();','room(i==420);V delta=i==420?V():V(-.94,0,0);auto save=place(delta);if(i!=420)action();details();F=save;camera();eye=eye+delta;target=target+delta;if(i==420){eye.z=2.88;fov=3.46f/(target-eye).len();}exposure=.79;')
(work/'main.cpp').write_text(m)
sp.run(['g++','-std=c++17','-w','-O3','-march=native','-ffast-math','-fopenmp',*['-I'+str(i) for i in (root,d,repo/'lib/cinema',repo/'lab/daylight',film,root.parent/'party-room')],work/'main.cpp','-l:libembree4.so.4','-o',work/'test'],check=True)
shutil.copy(d/'letters',work/'letters')
# Static poses, extract the approved dialogue envelope in a scratch copy.
if not (work/'speech').exists():
 for p in ['mix.py','takes.json','profile.json','audio']:(work/p).symlink_to(film/p)
 sp.run(['python','mix.py'],cwd=work,env={**os.environ,'D':str(work)},check=True)
sp.run(['../test'],cwd=stage,check=True)
sp.run(['node',repo/'lib/cinema/bake.mjs'],cwd=stage,check=True)
sp.run(['../test','1080','56','175','300'],cwd=stage,check=True)
shutil.copy(d/'event/volume.bin',stage/'volume.bin')
sp.run(['../test','1080','420'],cwd=stage,check=True)
for i,r in [(56,3.4),(175,4),(300,3.6),(420,1.5)]:
 base=work/'frames'/f'{i:03}'
 im=Image.open(base.with_suffix('.ppm')).filter(ImageFilter.GaussianBlur(1.1))
 mask=Image.open(base.with_suffix('.pgm')).filter(ImageFilter.MinFilter(9)).filter(ImageFilter.GaussianBlur(8))
 im=Image.composite(im.filter(ImageFilter.GaussianBlur(r)),im,mask)
 ImageEnhance.Color(im).enhance(.82).save(root/'views'/f'v{i}.jpg',quality=94,subsampling=0)
