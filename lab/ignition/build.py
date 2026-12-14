from pathlib import Path as P
import subprocess as sp,os,sys
d=P(sys.argv[1]).resolve()
lib=P('../../lib/v10rc/coach')
def adapt(path,out,hooks):
 s=path.read_text()
 for a,b in hooks:
  assert s.count(a)==1,a
  s=s.replace(a,b)
 (d/out).write_text(s)
adapt(lib/'grand.h','car.inc',[
 ('void rolling(int s,float z){','void rolling(int s,float z){\n Bound record;'),
 ('void coupe(){','#include "driver.h"\nvoid coupe(){'),
 (' cabinGlass();',' cabinGlass();if(withDriver)occupant();'),
 (' Tag category(1);',' Tag category(1); CarBound capture;')])
adapt(lib/'optics.h','glass.inc',[
 (' int k=h.mat.k;', ''' int k=h.mat.k;
 int part=component(h);
 if(depth==0){objectID=part;surfaceID=k;}
 V rest=part?invert(state->part[part],p):p;
 if(k==LIGHT && part==1)return flags&32?V(.12):h.mat.c*state->power;'''),
 (' if(!(flags&2)){',' V hitPoint=p;p=rest;\n if(!(flags&2)){'),
 ('    spread=.011+', '''    if(night){wet=max(wet,pool(p));r=r+wave(p)*wet;}
    spread=.011+'''),
 (' float mu=sat',' p=hitPoint;\n float mu=sat'),
 ('   float a=sin(1131*p.x)', '   V p=rest;float a=sin(1131*p.x)'),
 ('-axis.dot(d)','-state->part[1].vec(axis).dot(d)'),
 ('*(.47+retro*4.21)','*state->power*(.47+retro*4.21)')])
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I.','-I'+str(d),'-I../../lib/cinema','-I../../lab/daylight','-I'+str(lib),'main.cpp','-l:libembree4.so.4','-o',d/'run'],check=True)
