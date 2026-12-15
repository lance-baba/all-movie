"""Compile a separate motion pilot without changing the approved still cache."""
from pathlib import Path
import sys,os,subprocess as sp,hashlib,json
here=Path(__file__).resolve().parent
root=here.parents[1]
lab=root/'lab/weightless'
D=Path(os.environ['D']).resolve()
out=Path(sys.argv[1]).resolve()
out.mkdir(exist_ok=True)
sys.path.insert(0,str(root/'lib/v10rc'))
import studio
study,rows,key,cfg=studio.plan(lab,here/'cut-plan.json',D)
def replace(src,a,b):
    assert src.count(a)==1,a
    return src.replace(a,b)
src=(lab/'main.cpp').read_text().split('#include "develop.h"')[0]
src+='#include "moving.h"\n'
(out/'layout.inc').write_text(src)
src=(lab/'develop.h').read_text()
src=replace(src,'if(zone==1)shadow.make();else terrainBake();if(zone==5)cloud.bake();','// environment baked once per lighting configuration')
src=replace(src,'#include "clouds.h"','#include "moving-cloud.h"')
src=replace(src,'float scale=tanf','V side=a; a=a*cosf(rollAngle)+b*sinf(rollAngle); b=b*cosf(rollAngle)-side*sinf(rollAngle);\n float scale=tanf')
src=replace(src,'float a=ripple(x,z);','x+=at*.43f;z+=at*.154f;float a=ripple(x,z);')
(out/'moving.h').write_text(src)
cloud=(lab/'clouds.h').read_text()
cloud=replace(cloud,'V acc;','if(eye.z>0 && d.z<0)t=max(t,(-eye.z-.02f)/d.z); V acc;')
(out/'moving-cloud.h').write_text(cloud)
sp.run(['g++','-std=c++17','-O3','-ffast-math','-fopenmp','-march=native','-w',*['-I'+str(p) for p in [out,D,lab,root/'lib/cinema',root/'lab/daylight',root/'lib/v10/vendor']],here/'motion.cpp','-l:libembree4.so.4','-o',out/'pilot'],check=True)
(out/'binding.json').write_text(json.dumps(dict(study=key,proof=study['proof'],approval=studio.sha(lab/'review/approval.json'),renderer=studio.sha(out/'pilot'),sources={f:studio.sha(here/f) for f in ['route.h','motion.cpp','build.py','cut-plan.json']}),indent=2)+'\n')
