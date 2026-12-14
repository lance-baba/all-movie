"""Isolated full and deferred weather renders. Input is the original generated cache."""
import sys,subprocess as sp
from pathlib import Path as P
src=P(__file__).resolve().parent
lab=src.parent/'haiyan-motion'
cache,out=map(lambda p:P(p).resolve(),sys.argv[1:3])
out.mkdir(exist_ok=False)
def edit(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)

main=(lab/'main.cpp').read_text()
cap=(cache/'capture.inc').read_text()
layer=(src/'layer.inc').read_text()
opts=['g++','-std=c++17','-w','-O3','-march=native','-ffast-math','-fopenmp',
      '-I.','-I'+str(cache),'-I../../lib/cinema','-I../daylight']
# GCC fast-math changes unrelated rounding even for small source edits.
# Keep every compiled shading operation unchanged. Redirect just the rain
# call at compile time to an ABI-compatible recorder, not the original binary.
assembly=out/'frame.s'
sp.run([*opts,'main.cpp','-S','-o',assembly],cwd=lab,check=True)
symbol='_Z7showersRSt6vectorI1VSaIS0_EERKS_IfSaIfEEiiS0_S0_S0_f'
assembly.write_text(edit(assembly.read_text(),'\tcall\t'+symbol+'\n','\tcall\trecordRain\n'))
model=(lab/'../daylight/model.h').read_text()
structs=(model[:model.index('const V X(')]+'V rgb(int);\n'+
         model[model.index('enum Kind{'):model.index('const M iron')]+
         model[model.index('struct Face{'):model.index('Mesh sets')]+
         (lab/'../../lib/v10rc/rig.h').read_text().split('Pose rig[')[0])
recorder=out/'record.cpp'
recorder.write_text(structs+'extern V eye;extern float seconds;extern Pose rig[2];extern Mesh sets[3];'+layer[:layer.index('static void loadLayer')]+(src/'record.inc').read_text())
sp.run([*opts,assembly,recorder,'-l:libembree4.so.4','-o',out/'render'],cwd=lab,check=True)
prefix=main[:main.index('#include "resolve.cpp"')]
rain=(lab/'resolve.cpp').read_text()
variant=edit(rain,'void showers(', 'void alternateRain(')
variant=edit(variant,'  for(int j=0;j<n;j++){','  strength*=density;\n  for(int j=0;j<n;j++){')
variant=edit(variant,'i<135000','i<dropCount')
replay=prefix+layer+rain+'\nfloat density;int dropCount;\n'+variant
replay+=cap[:cap.index(' V f=')]+'''
 V f,a,b;float scale;
 vector<unsigned char> pixels(W*H*3);
 vector<V> linear(W*H);vector<float> range(W*H);
 loadLayer(getenv("LAYER"),W,H,S,linear,range,f,a,b,scale);
 if(density==1&&dropCount==135000)showers(linear,range,W,H,f,a,b,scale);
 else alternateRain(linear,range,W,H,f,a,b,scale);
 if(exposure!=1)for(auto &v:linear)v=v*exposure;
'''+cap[cap.index(' scatter(linear,W,H);'):]+'''
int main(int argc,char**argv){
 if(argc!=7||!getenv("LAYER"))return 1;
 density=atof(argv[4]);exposure=atof(argv[5]);dropCount=atoi(argv[6]);
 expose(atoi(argv[1]),atoi(argv[2]),argv[3]);return 0;
}
'''
finish=out/'finish.cpp'
finish.write_text(replay)
sp.run([*opts,finish,'-l:libembree4.so.4','-o',out/'finish'],cwd=lab,check=True)
