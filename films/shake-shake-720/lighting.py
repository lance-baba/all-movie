"""Build an episode-specific lighting variant without editing the pinned V09 source."""
from pathlib import Path
import os
b=Path(os.environ['B'])
tr=(Path(os.environ['D'])/'tracer.h').read_text()
a=tr.index(' V l=(sun+ball()')
z=tr.index(' V solar=',a)
tr=tr[:a]+''' float lit=leaf?(.231f+.57f*abs(nl)):sat(nl+rough);
 float visibility=lit>0?sunVisibility(leaf?p+sun*bias:q):0;
 float coeff=lit;
 lit*=visibility;
'''+tr[z:]
a=tr.index(' if(depth<2&&!(flags&4))')
z=tr.index(' if(scene==3)',a)
tr=tr[:a]+''' float ao=1;
 if(depth<2&&!(flags&4)){
  V w=(n+ball()).unit();
  ao=blocked(q,w,R(.28f,4.f))?.23f:(blocked(q,w,26)?.71f:1.09f);
  if(!depth&&!leaf&&blocked(q,(n+ball()).unit(),R(.02,.53)))ao*=.36f;
 }
'''+tr[z:]
tr=tr.replace(' if(!(flags&8))amb=', ''' V fill=amb*c;
 amb=amb*ao;
 if(!(flags&8))amb=''').replace(' return haze(a,t);',''' if(!depth){
  V direct=c*solar*coeff;
  if(k==METAL){direct=direct*.58f+solar*(coeff*powf(sat(bounceDot(n,d)),90));fill=fill*.58f;}
  guide={n,t,visibility,ao,direct,fill};
 }
 return haze(a,t);''').replace('bounceDot(n,d)','(d-n*(2*d.dot(n))).dot(sun)')
tr=tr.replace('V sky(V d){','#include "sunlight.h"\nV sky(V d){')
# Color-neutral transmission for the thin PP sides of the foreground boxes.
tr=tr.replace("if(k==GLASS&&depth<2){","""if(k==GLASS&&depth<2){
 if(p.y<1.38 && p.y>.933 && abs(p.x+.15)<.34 && abs(p.z+.81)<.29){
  V clear=shade(p-n*.0006f,d,depth+1);
  float rim=powf(1-sat(-n.dot(d)),3.8);
  return clear*V(.87,.9,.88)*(1-.69*rim)+refl*(.032f+.24f*rim)+V(.011,.017,.019)*(1+4*rim);
 }""")
(b/'tracer.h').write_text(tr)
(b/'engine.h').write_bytes(Path('../../lib/cinema/engine.h').read_bytes())
