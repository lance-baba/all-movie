from pathlib import Path
import sys,subprocess as sp
base=Path(__file__).resolve().parent
d=Path(sys.argv[1]).resolve()
s=(d/'resolve.cpp').read_text()
assert s.count(' if(getenv("DIRECT")){')==1
(d/'hybrid.inc').write_text(s.replace(' if(getenv("DIRECT")){',(base/'reflection.inc').read_text()+' if(getenv("DIRECT")){'))
(d/'hybrid.cpp').write_text((d/'three.cpp').read_text().replace('"resolve.cpp"','"hybrid.inc"'))
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../../lab/daylight','-I../../lib/v10rc/coach',d/'hybrid.cpp','-l:libembree4.so.4','-o',d/'hybrid'],cwd=base.parents[1]/'lab/ignition',check=True)
