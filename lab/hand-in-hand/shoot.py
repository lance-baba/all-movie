import os,sys,subprocess as sp
from pathlib import Path
b=Path(os.environ['B'])
d=Path(os.environ['D'])
if sys.argv[1]=='build':
 tr=(d/'tracer.h').read_text()
 tr=tr[:tr.index('void commit(){')]+'#include "cache.h"\n'+tr[tr.index('RTCRay ray('):]
 tr=tr.replace('const int id=r.hit.primID;','const int id=r.hit.primID+cached_room::offsets[r.hit.geomID];')
 tr=tr.replace('auto m=sets[r.hit.geomID].mat[id]', 'auto m=sets[r.hit.geomID>=3?0:r.hit.geomID].mat[id]')
 (b/'tracer.h').write_text(tr)
 (b/'engine.h').write_bytes(Path('../../lib/cinema/engine.h').read_bytes())
 sp.run(['g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-w','-I'+str(b),'-I.','-I../../lib/cinema','-I../daylight','main.cpp','-l:libembree4.so.4','-o',b/'movie'],check=True)
else:
 frames=sys.argv[2:] or [str(i) for i in range(264)]
 sp.run([b/'movie',sys.argv[1],*frames],check=True,cwd=d/'2')
