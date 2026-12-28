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
# Use the tested two-part BVH. The entire room is static in this shot.
tr=tr[:tr.index('void commit(){')]+'#include "cache.h"\n'+tr[tr.index('RTCRay ray('):]
tr=tr.replace('const int id=r.hit.primID;','const int id=r.hit.primID+cached_room::offsets[r.hit.geomID];')
tr=tr.replace('auto m=sets[r.hit.geomID].mat[id]', 'auto m=sets[r.hit.geomID>=3?0:r.hit.geomID].mat[id]')
(b/'tracer.h').write_text(tr)
(b/'engine.h').write_bytes(Path('../../lib/cinema/engine.h').read_bytes())
