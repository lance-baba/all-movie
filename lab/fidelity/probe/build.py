import hashlib,json,subprocess as sp,os,sys
from pathlib import Path
d=Path(os.environ['D']).resolve()
p=Path(os.environ['P']).resolve()
repo=Path('../..').resolve()
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def compile_cpp(source,name):
 sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',
        '-I'+str(d),'-I'+str(repo/'lib/cinema'),'-I'+str(repo/'lab/daylight'),
        source,'-l:libembree4.so.4','-o',d/name],check=True)
if __name__=='__main__':
 sp.run([sys.executable,'../patina/probe/verify.py'],cwd='../patina',check=True)
 pin=json.loads((repo/'lib/cinema/core.json').read_text())
 shots=json.load(open('../patina/review/render.json'))
 assert sha(p/'tracer.h')==shots['tracer']==pin['tracer'] and sha(p/'letters')==shots['letters']
 (d/'tracer.h').write_bytes((p/'tracer.h').read_bytes())
 rig=(repo/'films/daylight09/rig.h').read_text()
 old=Path('../patina/probe/diagnose.cpp').read_text()
 (d/'path.h').write_text(rig[:rig.index('Rig camera(')]+old[old.index('constexpr int countFrames'):old.index('V bend(')])
 store=d/'motion'
 store.mkdir(exist_ok=True)
 (store/'letters').write_bytes((p/'letters').read_bytes())
 compile_cpp('probe/capture.cpp','capture')
 sets=json.load(open('../patina/profile.json'))['sets']
 for name in sys.argv[1:] or ('orbit','street','pump'):
  i=sets[name]
  wd=store/str(i)
  (wd/'samples').mkdir(exist_ok=True,parents=True)
  for f in ('mesh.bin','volume.bin','volume.cfg','hero.ppm'):
   assert sha(p/str(i)/f)==shots['sets'][name][f.split('.')[0] if f=='hero.ppm' else f]
  (wd/'volume.bin').write_bytes((p/str(i)/'volume.bin').read_bytes())
  sp.run([d/'capture',str(i)],cwd=wd,check=True)
