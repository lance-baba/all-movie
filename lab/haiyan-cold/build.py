"""Generate an isolated experimental build from verified scene code only."""
from pathlib import Path
import sys, hashlib, json, subprocess as sp
base=Path(__file__).resolve().parent
lab=base.parent
kit,dst=[Path(p).resolve() for p in sys.argv[1:]]
dst.mkdir(exist_ok=False)
src=kit/'source'
def edit(s,old,new):
    if s.count(old)!=1:raise ValueError(old)
    return s.replace(old,new)
for k,v in json.loads((kit/'setup.json').read_text())['inputs'].items():
    if hashlib.sha256((src/k).read_bytes()).hexdigest()!=v:raise ValueError(k)
main=(lab/'haiyan-motion/main.cpp').read_text().split('#include "shade.inc"')[0]
main=edit(main,'#include "bay.inc"','#include "mesh.inc"\n#include "bay.inc"')
(dst/'bay.inc').write_text(edit((src/'bay.inc').read_text(),'skin(533,471','ocean(533,471'))
shade=(src/'shade.inc').read_text()
shade=edit(shade,' t=h.t;',' if(depth==0) recordHit(h);\n t=h.t;')
shade=edit(shade,'  t=199;','  if(depth==0)primary.group=Sky;\n  t=199;')
(dst/'shader.inc').write_text(edit(shade,'!h.find(o,d,170)','!intersect(h,o,d)'))
scatter=(src/'diffuse.inc').read_text()
for a in ['for(int y=0;y<h;y++)for(int x=0;x<w;x++){','for(int i=0;i<H;i++)for(int j=0;j<W;j++){']:
    # First pass accumulates into 4x4 bins; only parallelize independent writes.
    scatter=scatter.replace(a,'\n #pragma omp parallel for if(h>64)\n '+a)
scatter=scatter.replace('#pragma omp parallel for if(h>64)','',1)
(dst/'diffuse.inc').write_text(scatter)
(dst/'take.cpp').write_text(main+'\n#include "take.inc"\n')
subprocess=sp.run(['g++','-w','-std=c++17','-march=native','-O3','-ffast-math','-fopenmp',
    '-I'+str(dst),'-I'+str(base),'-I.','-I'+str(src),'-I../../lib/cinema','-I../daylight',
    dst/'take.cpp','-l:libembree4.so.4','-o',dst/'take'],cwd=lab/'haiyan-motion',check=True)
