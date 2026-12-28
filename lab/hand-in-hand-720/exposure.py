def lighting(tr):
 tr=tr.replace('V sky(V d){','#include "sunhd.h"\nV sky(V d){')
 a=tr.index(' V l=(sun+ball()')
 z=tr.index(' V solar=',a)
 tr=tr[:a]+''' float coeff=leaf?(.231f+.57f*abs(nl)):sat(nl+rough);
 float vis=coeff>0?sunshine(leaf?p+sun*bias:q):0;
 float lit=coeff*vis;
'''+tr[z:]
 a=tr.index(' if(depth<2&&!(flags&4))')
 z=tr.index(' if(scene==3)',a)
 tr=tr[:a]+''' V baseAmb=amb;
 float ao=1;
 if(depth<2&&!(flags&4)){
  V w=(n+ball()).unit();
  if(blocked(q,w,R(.28f,4.f)))ao=.23f;
  else if(blocked(q,w,26))ao=.71f;
  else ao=1.09f;
  if(!depth&&!leaf&&blocked(q,(n+ball()).unit(),R(.02,.53)))ao*=.36f;
 }
 amb=amb*ao;
'''+tr[z:]
 return tr.replace(' return haze(a,t);',''' if(!depth){
  V direct=c*solar*coeff,fill=c*baseAmb;
  if(k==METAL){direct=direct*.58f+solar*(coeff*powf(sat((d-n*(2*d.dot(n))).dot(sun)),90));fill=fill*.58f;}
  group={n,t,vis,ao,direct,fill,r.hit.geomID==5?1:0};
 }
 return haze(a,t);''')
