import sys,os,subprocess as sp
from pathlib import Path
here=Path(__file__).resolve().parent
repo=here.parents[2]
lab=repo/'lab/wildflight'
tmp=Path(sys.argv[1]).resolve()
tmp.mkdir(parents=True,exist_ok=True)
orig=Path(sys.argv[2]).resolve()
which=sys.argv[3]
from puppet import rig
(tmp/"puppet.h").write_text(rig(lab/"walker.h"))
layout=(lab/'main.cpp').read_text()
if which=="film":layout=layout.replace("walker.h","puppet.h")
(tmp/'layout.inc').write_text(layout[:layout.index('int main(')])
if which=='film':
    tracer=(orig/'tracer.h').read_text()
    start='const int id=r.hit.primID;'
    assert tracer.count(start)==1
    tracer=tracer.replace(start,start+'V geom=n;n=normalAt(id,r.hit.u,r.hit.v,d,n);')
    tracer=tracer.replace('V q=p+n*bias;', 'V q=p+geom*bias;')
    engine=(repo/'lib/cinema/engine.h').read_text()
    (tmp/'lens.h').write_text(engine.replace('#include "tracer.h"', '#include "normals.h"\n'+tracer))
    (tmp/'layout.inc').write_text(layout[:layout.index('int main(')].replace('engine.h','lens.h'))
inc=[tmp,here,orig,lab,repo/'lib/cinema',repo/'lab/daylight',repo/'lib/v10/vendor']
sp.run(['g++','-std=c++17','-fopenmp','-O3','-march=native','-ffast-math','-w',*['-I'+str(i) for i in inc],here/(which+'.cpp'),'-l:libembree4.so.4','-o',tmp/which],check=True)
