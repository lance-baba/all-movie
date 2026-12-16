from pathlib import Path
import sys, tempfile, shutil, subprocess
here=Path(__file__).resolve().parent
root=here.parents[1];h=root/'lab/heaven';a=root/'lab/ascend'
sys.path.insert(0,str(h))
import lighting
def build(dst):
 lighting.verify()
 dst=Path(dst).resolve();dst.mkdir(exist_ok=True)
 with tempfile.TemporaryDirectory() as w:
    top=Path(w); b=top/'lab/heaven';b.mkdir(parents=True)
    for name in ('lab/daylight','lab/sky-gate','films','lib'):(top/name).symlink_to(root/name)
    for f in h.glob('*.h'):shutil.copy(f,b)
    sh=(h/'build').read_text()
    sh=sh[:sh.index('g++ -DJADE')]+'''cp lab/heaven/serene.in "$tmp/serene.h"
sed -i 's/airborne=0,riding=0,bank=0/airborne=wind::air(T),riding=wind::ride(T),bank=wind::bank(T)/;s/float sweep=0/float sweep=ease(16.68,17.56,T)/' "$tmp/runner.h"
''' +sh[sh.index('g++ -DJADE'):]
    (b/'build').write_text(sh)
    (b/'serene.in').write_text((root/'films/skyroad/serene.h').read_text())
    air=(h/'air.h').read_text().replace('352,AH=198','192,AH=108')
    haze=(a/'haze.in').read_text().replace('T<7 && u<101','eye.z>10 && u<101').replace('T<5?.016:.042','.032*ease(10,38,eye.z)').replace('T<5?.24:.47','.44').replace('ease(100,23,u)','ease(42,12,u)').replace('ss<7','ss<3').replace('step/7','step/3').replace('1.f/7','1.f/3')
    (b/'air.h').write_text(air.replace('    if(b>.001){',haze+'\n    if(b>.001 && water>0){'))
    sets=(a/'sets.in').read_text()
    sets=sets.replace('panel({0,0,-74},X*340,-Z*323','panel({0,0,-16},X*145,-Z*46')
    sets=sets.replace('for(int k=0;k<14;k++)twig','for(int k=0;k<0;k++)twig').replace('for(int k=0;k<4;k++)cottage','for(int k=0;k<0;k++)cottage').replace('k<7;k++){\n  V p(j*R(5.7','k<4;k++){\n  V p(j*R(5.7').replace('R(-52,4)','R(-38,4)').replace('R(-43,2)','R(-37,2)')
    sets=sets[:sets.index(' Frame orig=')]+ ' }\n'
    sets=sets.replace('for(int i=0;i<17;i++)crane','for(int i=0;i<0;i++)crane').replace('for(int k=0;k<4;k++)spur','for(int k=0;k<0;k++)spur')
    main=(h/'main.cpp').read_text().split('int main(')[0]+sets+(here/'route.in').read_text()
    (b/'main.cpp').write_text(main)
    subprocess.run(['bash',b/'build',dst],cwd=top,check=True)
if __name__=='__main__':build(sys.argv[1])
