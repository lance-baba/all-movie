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
tr=tr.replace('if(k==LIGHT)return haze(c,t);','if(k==LIGHT){if(!depth)guide={n,t,0,0,V(),V()};return haze(c,t);}')
tr=tr.replace('V sky(V d){','#include "sunlight.h"\nV sky(V d){')
(b/'tracer.h').write_text(tr)
(b/'engine.h').write_bytes(Path('../../lib/cinema/engine.h').read_bytes())
tr=tr.replace(' V a=c*(amb+solar*lit);',''' V a=c*(amb+solar*lit);
 V local=p-V(2.313,0,-1.206);
 if(local.y<.135&&local.z<-.001&&abs(local.x)<.32){
   float s=mix(1.f,.076f,sat(-local.z/.155f));
   a=a*s;fill=fill*s;coeff*=s;
 }
 a=a+lighting(p,d,n,q,c,k);''')
tr=tr.replace(' if(k==LIGHT){if(!depth)', """ if(k==58){
 if(!depth)guide={n,t,0,0,V(),V()};
 if(depth||ledGain<.02f)return V(.012,.022,.034);
 V z=p-monitor.o;
 float u=z.dot(monitor.x)/.0695,v=z.dot(monitor.y)/.039;
 V ax=beamDir.cross(Y).unit();
 V ray=(beamDir+ax*u*.92+Y*(v*.52-.14)).unit();
 V img=shade(led+beamDir*.003,ray,1);
 return (img*.82f+V(.017,.037,.062))*ledGain+V(.01,.016,.023)*(1-ledGain);
 }
 if(k==LIGHT){if(!depth)""")
(b/'tracer.h').write_text(tr)
