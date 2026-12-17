"""Compile a stand-alone pose exporter without modifying the light-locked renderer."""
from pathlib import Path
import tempfile,sys,shutil,subprocess
HERE=Path(__file__).resolve().parent
LAB=HERE.parents[1]
ROOT=LAB.parents[1]
sys.path.insert(0,str(LAB))
import lighting

def build(out):
    lighting.verify()
    with tempfile.TemporaryDirectory() as tmp:
        top=Path(tmp)
        lab=top/'lab/heaven'
        lab.mkdir(parents=True)
        for name in ['lab/sky-gate','lab/daylight','films','lib']:
            (top/name).symlink_to(ROOT/name)
        for src in [LAB/'build',*LAB.glob('*.h')]:
            shutil.copy(src,lab/src.name)
        # Observe actual root bindings in the isolated exporter only.
        header=lab/'creatures.h'
        hook='saveCage(skin,cells);'
        code=header.read_text()
        if code.count(hook)!=1:raise ValueError('cage export hook changed')
        edge='for(int r=0;r<4;r++)for(int z=0;z<2;z++){'
        if code.count(edge)!=1:raise ValueError('scale export hook changed')
        code=code.replace(edge, 'if(plates){fwrite(samples,sizeof(V),15,plates);fwrite(&n,sizeof(V),1,plates);}'+edge)
        header.write_text(code.replace(hook,hook+' saveRoots(roots);'))
        prefix=(LAB/'main.cpp').read_text().split('#include "creatures.h"')[0]
        (lab/'main.cpp').write_text(prefix+(HERE/'export.cpp.in').read_text())
        subprocess.run(['bash',lab/'build',top],check=True)
        shutil.copy(top/'heaven',out)
if __name__=='__main__':
    build(Path(sys.argv[1]).resolve())
