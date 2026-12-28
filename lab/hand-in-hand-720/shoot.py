import os,sys,subprocess as sp
from pathlib import Path
b=Path(os.environ['B'])
d=Path(os.environ['D'])
if sys.argv[1]=='build':
 tr=(d/'tracer.h').read_text()
 tr=tr[:tr.index('void commit(){')]+'#include "cache.h"\n'+tr[tr.index('RTCRay ray('):]
 tr=tr.replace('const int id=r.hit.primID;','const int id=r.hit.primID+cached_room::offsets[r.hit.geomID];')
 tr=tr.replace('auto m=sets[r.hit.geomID].mat[id]', 'auto m=sets[r.hit.geomID>=3?0:r.hit.geomID].mat[id]')
 from exposure import lighting
 (b/'tracer.h').write_text(lighting(tr))
 (b/'engine.h').write_bytes(Path('../../lib/cinema/engine.h').read_bytes())
 cmd=['g++','-std=c++17','-O3','-ffast-math','-march=native','-fopenmp','-w','-I'+str(b),'-I.','-I../../lib/cinema','-I../daylight','main.cpp','-l:libembree4.so.4' ]
 sp.run(cmd+['-o',b/'movie'],check=True)
 sp.run(cmd+['-DCLOSEUPS','-o',b/'portraits'],check=True)
else:
 frames=sys.argv[2:] or [str(i) for i in range(528)]
 # The 184 facial reaction frames were filmed before the final pass on the hands.
 def is_closeup(k):return 36<=k<72 or 318<=k<356 or 396<=k<506
 for exe,close in [('movie',False),('portraits',True)]:
  selected=[x for x in frames if is_closeup(int(x))==close]
  if selected:sp.run([b/exe,sys.argv[1],*selected],check=True,cwd=d/'2')
