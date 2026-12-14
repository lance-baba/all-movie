"""Build a new adapter without modifying any legacy shot."""
import json,sys,subprocess as sp,shutil,hashlib
from pathlib import Path
here=Path(__file__).resolve().parent
repo=here.parents[2]
q=repo/'lab/qingling'
def digest(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def build(cache,out):
    for scene,stage in [('summit','art'),('qingling','plan')]:
        sp.run([sys.executable,'skills/cinematic/gate.py','lab/'+scene,stage],cwd=repo,check=True)
    lock=json.loads((q/'review/build.json').read_text())
    inputs={**{'optics/'+k:v for k,v in lock['executable_and_headers'].items() if k in ['grid.h','tracer.h']},
            'letters':lock['executable_and_headers']['letters'],'optics/mountain.h':lock['shot3_optics']['mountain.h']}
    for name,h in json.loads((q.parent/'summit/review/render.json').read_text())['sets']['summit'].items():
        if name in ['mesh.bin','direction.bin','volume.bin','volume.cfg']:inputs['6/'+name]=h
    out.mkdir()
    (out/'6').mkdir()
    for name,h in inputs.items():
        src=cache/name
        if digest(src)!=h:raise ValueError(name)
        (out/name.replace('optics/','')).symlink_to(src.resolve())
    shutil.copyfile(q/'main.cpp',out/'main.cpp')
    sp.run(['patch','--batch','-o',out/'resolve.cpp',q/'resolve.cpp',here/'sampling.patch'],check=True)
    inc=[out,q,repo/'lib/cinema',repo/'lab/daylight']
    sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',*['-I'+str(a) for a in inc],out/'main.cpp','-l:libembree4.so.4','-o',out/'take'],check=True)
    files=['take','main.cpp','resolve.cpp',*(k.replace('optics/','') for k in inputs)]
    (out/'binding.json').write_text(json.dumps({f:digest(out/f) for f in files},indent=2)+'\n')
if __name__=='__main__':build(*(Path(p).resolve() for p in sys.argv[1:]))
