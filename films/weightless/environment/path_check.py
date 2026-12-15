"""Geometry-only recheck for the accepted travel path on the new terrain."""
from pathlib import Path
import os,subprocess,sys
here=Path(__file__).resolve().parent
repo=here.parents[2]
film=here.parent
lab=repo/'lab/wildflight'
cache=Path(os.environ['D']).resolve()
source=(film/'preflight.cpp').read_text()
assert source.count('lab/weightless/main.cpp')==1
source=source.replace('lab/weightless/main.cpp','lab/wildflight/main.cpp')
a='float a=tanf(q.angle*PI/360.f);'
assert source.count(a)==1
source=source.replace(a,a+"""
   float roll=(zone==2?-.067f:zone==3?.143f:-.148f)*sinf(TAU*j/n);
   V horiz=right;
   right=horiz*cosf(roll)+up*sinf(roll);
   up=up*cosf(roll)-horiz*sinf(roll);""")
src=cache/'terrain_preflight.cpp'
src.write_text(source)
exe=cache/'terrain_preflight'
subprocess.run(['g++','-std=c++17','-w','-fopenmp','-march=native','-ffast-math','-O3',*['-I'+str(p) for p in [cache,film,lab,repo/'lib/cinema',repo/'lab/daylight',repo/'lib/v10/vendor']],src,'-o',exe,'-l:libembree4.so.4'],check=True)
rc=0
for i in range(2,5):
    rc|=subprocess.run([exe,str(i)]).returncode
sys.exit(rc)
