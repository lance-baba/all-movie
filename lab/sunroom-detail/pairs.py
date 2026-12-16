"""Reproduce the close-ups with the same camera definitions and each set's own bounce bake."""
from pathlib import Path
from PIL import Image
import os, subprocess as sp, hashlib, json
root=Path.cwd()
d=Path(os.environ['D']).resolve()
old=d/'before'
old.mkdir(exist_ok=True)
out=Path('views')
out.mkdir(exist_ok=True)
def run(wd,*args):sp.run(list(map(str,args)),cwd=wd,check=True)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
src=Path('main.cpp').read_text()
main=''.join(line for line in src.splitlines(True) if 'lib/home/' not in line and 'home::begin();' not in line)
(old/'main.cpp').write_text(main)
ref=json.load(open('../sunroom/review/render.json'))['sets']['sunroom']['volume.bin']
if not (old/'volume.bin').exists() or any(not (old/f'b{i}.ppm').exists() for i in range(11,19)):
 run(root,'g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I../sunroom','-I../../lib/cinema','-I../daylight',old/'main.cpp','-l:libembree4.so.4','-o',d/'base')
 run(old,d/'base',3)
 run(old,'node',root/'../../lib/cinema/bake.mjs')
 for i in range(11,19):run(old,d/'base',3,1600,3,f'b{i}.ppm',0,i)
assert sha(old/'volume.bin')==ref
def save(p,name,width):
 im=Image.open(p)
 assert im.size==(width,width//2)
 im.save(out/(name+'.jpg'),quality=94,subsampling=0,optimize=True)
for i in range(11,19):save(old/f'b{i}.ppm',f'old{i}',1600)
for i,label in [(4,'entrance'),(5,'coffee'),(0,'sunroom')]:
 (out/f'old{i}.jpg').write_bytes(Path('../sunroom/views/'+label+'.jpg').read_bytes())
for i in [5,11,14,16,18,4,12,13,17,15,19]:
 w=2048 if i<10 else 1600
 p=d/'3'/f'n{i}.ppm'
 run(d/'3',d/'lens',3,w,3,p,0,i)
 save(p,f'new{i}',w)
 print(i,flush=True)
