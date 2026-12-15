"""Compile the signed still shaders with the film's existing centred 12 Hz clock."""
import sys,os,subprocess as sp,json
from pathlib import Path
from meter import study,here,repo,sha,check
sys.path.insert(0,str(repo/'lib/v10rc'))
import studio
film=here.parent
cache=Path(os.environ['D']).resolve()
def validate():
    data,shots,key,cfg=studio.plan(study,here/'flight.json',cache)
    check([s['set'] for s in shots]==['alps','dunes','reef'],'route')
    check(data['cuts']==[[0,119],[120,239],[240,359]],'duration')
    return dict(key=key,approval=sha(study/'review/approval.json'),proof=data['proof'],
      sources={str(f.relative_to(repo)):sha(f) for f in [here/'retain.h',here/'motion_build.py',here/'flight.json',here/'meter.py',film/'motion.cpp',film/'route.h',film/'try.sh']})
def patch(text,old,new):
    check(text.count(old)==1,old)
    return text.replace(old,new)
def build(out):
    binding=validate()
    out.mkdir()
    layout=(study/'main.cpp').read_text().split('#include "develop.h"')[0]
    (out/'layout.inc').write_text(layout+'#include "retain.h"\n#include "moving.h"\n')
    water=(study/'lagoon.h').read_text()
    # Advect only the small surface normals. The seabed stays fixed. Phase zero at 2.5 s.
    water=patch(water,'float swell=fb','x+=(at-2.5f)*.43f;z+=(at-2.5f)*.154f;float swell=fb')
    water=patch(water,'float eta=1','x=p.x;z=p.z;float eta=1')
    (out/'sea.h').write_text(water)
    view=(study/'develop.h').read_text()
    view=patch(view,'#include "lagoon.h"','#include "sea.h"')
    view=patch(view,'if(zone==1)shadow.make();else terrainBake();if(zone==5)cloud.bake();','// cached after scene commit')
    view=patch(view,'float scale=tanf','V side=a; a=a*cosf(rollAngle)+b*sinf(rollAngle); b=b*cosf(rollAngle)-side*sinf(rollAngle);\n float scale=tanf')
    # When enabled, sample the high-risk region of the image with the full grid.
    # Boundaries are in view-direction space, not baked into a fixed screen patch.
    view=patch(view,'V c;float z=0;', '''V c;float z=0;
  int strata=S;
  if(adapt && zone==4 && S==7){
    V look=(f+(a*(.5f-(j+.5f)/H)+b*(1-2*(i+.5f)/W))*scale).unit();
    float incidence=Y.dot((sun-look).unit());
    if(incidence<.965f && look.y<-.67f)strata=4;
  }
''')
    start=view.index('  for(int k=0;k<S;k++)')
    end=view.index('  linear[ix]=',start)
    import re
    view=view[:start]+re.sub(r'\bS\b','strata',view[start:end])+view[end:]
    (out/'moving.h').write_text(view)
    program=(film/'motion.cpp').read_text()
    program=patch(program,'float rollAngle=0;', '#include <cstdlib>\nconst bool adapt=getenv("ADAPT")!=nullptr;\nfloat rollAngle=0;')
    program=patch(program,'zone=region[shot];layout();camera(0);flags=mask;', '''if(shot<2||shot>4||begin<0||count<1||begin+count>60||v10::rate!=12)return 2;
 zone=region[shot];layout();retain();camera(0);flags=mask;
 if(getenv("GEOMETRY")){exportMesh();return 0;}''')
    # Same time / precomputed lighting for all sampling settings in one exposure probe.
    program=patch(program,'  expose(w,S,path.c_str());','''  if(getenv("BRACKET")){
   for(int s:{1,2,3,4,5,6,7})expose(w,s,(path+"."+to_string(s*s)).c_str());
  }else expose(w,S,path.c_str());''')
    (out/'shoot.cpp').write_text(program)
    sp.run(['g++','-std=c++17','-O3','-ffast-math','-fopenmp','-march=native','-w',*['-I'+str(p) for p in [out,cache,study,film,here,repo/'lib/cinema',repo/'lab/daylight',repo/'lib/v10/vendor']],out/'shoot.cpp','-l:libembree4.so.4','-o',out/'pilot'],check=True)
    binding['renderer']=sha(out/'pilot')
    (out/'binding.json').write_text(json.dumps(binding,indent=2)+'\n')
if __name__=='__main__':build(Path(sys.argv[1]).resolve())
