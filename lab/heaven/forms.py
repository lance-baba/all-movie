"""Local, unlit three-angle inspection. Compiles a disposable copy of the study."""
from pathlib import Path
import os, tempfile, shutil, subprocess as sp, sys
from PIL import Image
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
OBJECTS=[
    ('belfry','belfry({})',36,157),
    ('instrument','observatory({},47)',-8,157),
    ('cloister','gallery({},0,11,8,9,false)',6,112),
    ('moon-gate','moonGarden({},0,1.2)',8,77),
    ('terrace','lookout({},0,1)',-7,84),
    ('steps','pilgrimSteps({-37,0,0},{37,18,0},12)',-17,109),
    ('town','hamlet({},0,15,1)',4,104),
    ('crane','crane({},1,.72,Z)',0,3),
    ('lintel','coffers();sunDisk()',10.5,11),
    ('ledge','buttress({},6,18,7)',-8,21),
    ('fir','mountainPine({},12)',6,16),
    ('dragon','F.o=-spineAt(9.2,0);riverDragon(9.2);F=Frame{}',0,44)]
# Head-sized inspections from the side, oblique and above. The model moves,
# the verification camera does not alter the locked production path.
for name,t in [('relaxed',8.27),('open',9.43),('turn',9.81)]:
    code=(f'V a=spineAt({t},0);V axis=(spineAt({t},.14)-spineAt({t},-.14)).unit();'
          'V side=Y.cross(axis).unit(),up=axis.cross(side);'
          'auto rotate=[&](V v){return V(v.dot(axis),v.dot(up),-v.dot(side));};'
          'F.x=rotate(X);F.y=rotate(Y);F.z=rotate(Z);F.o=-F.vec(a)+X*6;'
          f'riverDragon({t});F=Frame{{}}')
    OBJECTS.append((name,code,-1,21))

for frame in (214,235):
    OBJECTS.append((f"scapula-{frame}", f"F.o=-spineAt({frame}/24.f,15.4);riverDragon({frame}/24.f);F=Frame{{}}",-2,19))

def inspect(out):
    import lighting
    lighting.verify()
    out.mkdir(parents=True,exist_ok=False)
    with tempfile.TemporaryDirectory() as t:
        top=Path(t)
        lab=top/'lab/heaven'
        lab.mkdir(parents=True)
        for rel in ('lab/sky-gate','lab/daylight','films','lib'):
            (top/rel).symlink_to(ROOT/rel)
        for src in [HERE/'build',*HERE.glob('*.h')]:
            shutil.copy(src,lab/src.name)
        code=(HERE/'main.cpp').read_text()
        start=code.index('   if(j==0)belfry')
        end=code.index('   commit();',start)
        calls='   float y=0,distance=0;\n'+''.join(
            f'   if(j=={i}){{{f};y={h};distance={d};}}\n' for i,(_,f,h,d) in enumerate(OBJECTS))
        code=code[:start]+calls+code[end:]
        code=code.replace('for(int j=0;j<3;j++){\n   sets',f'for(int j=0;j<{len(OBJECTS)};j++){{\n   sets')
        code=code.replace('Y*(j==0?36:j==1?-8:6)','Y*y').replace('v*(j==2?112:157)','v*distance')
        code=code.replace('camera(p+v*distance', 'if(j>=12&&v.x>.5)v=V(-.8,.08,.6);camera(p+v*distance')
        (lab/'main.cpp').write_text(code)
        sp.run(['bash',lab/'build',top],check=True)
        rgb=sp.check_output([top/'heaven','512','4','0'],env=dict(os.environ,SHAPES='1',OMP_NUM_THREADS='4'))
        n=512*288*3
        if len(rgb)!=len(OBJECTS)*n*3:raise ValueError('missing view')
        for name,_,_,_ in OBJECTS:
            strip=Image.frombytes('RGB',(512,288*3),rgb[:3*n])
            strip.save(out/(name+'.png'))
            rgb=rgb[3*n:]
    print('Local form study only.')
if __name__=='__main__':
    inspect(Path(sys.argv[1]))
