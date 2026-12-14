"""Exercise the C++ adapter against the actual Qingling movement formulas."""
from pathlib import Path
import subprocess
import tempfile

here = Path(__file__).resolve().parent
motion = (here / '../../lab/qingling/motion.inc').read_text()
formula = motion[motion.index('float vibration('):motion.index('V waterNormal(')]
with tempfile.TemporaryDirectory() as folder:
    path = Path(folder)
    for kind, node in [('shake','body'),('tick','needle'),('pickup','body')]:
        (path/kind).write_bytes(subprocess.check_output(['node',here/'bake.mjs',kind,'0',node]))
    code = """
#include "track.h"
#include <cassert>
using namespace motion951;
constexpr float TAU=6.28318530718f;
float seconds, motionTime;
int shotID;
float sq(float x){return x*x;}
float remap(float a,float b,float t){
    float x=std::clamp((t-a)/(b-a),0.f,1.f);
    return x*x*(3-2*x);
}
""" + formula + """
struct V {double x,y,z;V(double a,double b,double c):x(a),y(b),z(c){}};
int main(){
    Track cup("shake"),clock("tick"),grip("pickup");
    for(int i=0;i<=288;i++){
        double t=i/120.;
        shotID=3;action(t);
        auto p=cup.at(t).apply(V(0,0,0));
        assert(fabs(p.x-.00044*(2*motionTime-1))<1e-7);
        assert(fabs(p.z-.00182*(2*motionTime-1))<1e-7);
        shotID=6;action(t);
        auto q=clock.at(t).apply(V(0,1,0));
        double angle=(36+2*motionTime)*TAU/60;
        assert(fabs(q.x-sin(angle))<1e-6 && fabs(q.y-cos(angle))<1e-6);
    }
    assert(grip.at(-1).y==0 && grip.at(2.12).y>0 && grip.at(8).y>.13);
}
"""
    (path/'test.cpp').write_text(code)
    subprocess.run(['g++','-std=c++17','-I',here,'test.cpp','-o','test'],cwd=path,check=True)
    subprocess.run([path/'test'],cwd=path,check=True)
    print('PASS CSV / C++ and Qingling S03 + S06 at 289 timestamps')
