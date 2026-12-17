"""Linux maintainer tool. Existing asset authorship and seeds remain in the repo."""
import os,math,sys,subprocess as sp,shutil
from pathlib import Path
here=Path(__file__).resolve().parent
root=here.parents[1]
out=Path(sys.argv[1]).resolve()
def run(*args,cwd):
    sp.run(args,cwd=cwd,check=True,env=dict(os.environ,D=str(cwd),PYTHONDONTWRITEBYTECODE='1'))
def native(d,src,inc=()):
    (d/'export.cpp').write_text(src)
    run('g++','-w','-O3','-std=c++17','-ffast-math','-fopenmp','-I.',*['-I'+str(root/p) for p in (*inc,'lab/daylight','lib/v10/vendor','lab/v10gpu')],'export.cpp','-l:libembree4.so.4','-o','extract',cwd=d)
    run('./extract',cwd=d)
for scene in sys.argv[2:] or ['bath','station','heaven']:
    d=out/scene;d.mkdir(parents=True,exist_ok=True)
    if scene=='bath':
        folder=root/'lib/cinema/v08'
        js='\n'.join((folder/f).read_text() for f in ('world.js','baths.js'))
        (d/'mesh.cjs').write_text(js+'''
require("fs").writeFileSync("raw",Buffer.from(geometry(2,scenes[2].seed,true).buffer))
''')
        run('node','mesh.cjs',cwd=d)
        native(d,'''#include "model.h"
#include "light.h"
#include "extract.h"
int main(){
 FILE *in=fopen("raw","rb");float f[30];
 while(fread(f,sizeof f,1,in)){
 auto v=[&](int i){return V(f[i],f[i+1],f[i+2]);};
 tri(v(0),v(10),v(20),M(v(6),int(f[9])));
 }
 return extract({5.78,3.44,8.72},{-2.47,2.38,-4.18},{-.913,.354,-.539},tanf(31*PI/180));}''')
    elif scene=='station':
        folder=root/'lab/summit'
        sp.run([sys.executable,root/'lib/cinema/build.py'],cwd=folder,env=dict(os.environ,D=str(d),CPLUS_INCLUDE_PATH=str(root/'lib/v10/vendor'),PYTHONDONTWRITEBYTECODE='1'),check=True)
        src=(folder/'main.cpp').read_text().split('int main(')[0]
        native(d,src+'''#include "extract.h"
int main(){ scene=6;seed=31415;stepSize=.375;initNoise();sun=V(.711,.51,-.83).unit();
way();building();valley();frame(0);return extract(eye,target,sun,tanf(fov*PI/360));}''',('lab/summit','lib/cinema'))
    elif scene=='heaven':
        work=d/'src';work.mkdir(exist_ok=True)
        for p in ('lib','films','lab/daylight','lab/sky-gate'):
            (work/p).parent.mkdir(exist_ok=True)
            if not (work/p).exists():(work/p).symlink_to(root/p)
        h=work/'lab/heaven';h.mkdir(exist_ok=True)
        for p in (root/'lab/heaven').glob('*.h'):shutil.copy(p,h)
        shutil.copy(here/'extract.h',h)
        shutil.copy(root/'lab/heaven/build',h)
        s=(root/'lab/heaven/main.cpp').read_text().split('int main(')[0]
        (h/'main.cpp').write_text(s+'''#define SKY_EXPORT
#include "extract.h"
int main(){scene=2;seed=587;sets[0].tri.reserve(41000000);sets[0].mat.reserve(41000000);
 realm();return extract({89,350,-826},{60,318,-1086},sun,.78);}''')
        run('bash',h/'build',d,cwd=d)
        run('./heaven',cwd=d)
    else:raise ValueError(scene)
