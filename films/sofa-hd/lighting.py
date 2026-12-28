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
tr=tr.replace('rtcSetGeometryMask(g,i?2:1);','if(!first)rtcSetGeometryBuildQuality(g,RTC_BUILD_QUALITY_LOW);rtcSetGeometryMask(g,i?2:1);')
# Keep the fixed room BVH across frames. Embree uses IDs 3..5 for actors.
tr=tr.replace('auto dev=rtcNewDevice("threads=4");world=rtcNewScene(dev);','''static auto dev=rtcNewDevice("threads=4");
 static bool first=true;
 if(first){world=rtcNewScene(dev);rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);}
 else if(rtcGetGeometry(world,3)) rtcDetachGeometry(world,3);
 ''').replace('rtcAttachGeometryByID(world,g,i);','rtcAttachGeometryByID(world,g,i+(first?0:3));').replace('rtcCommitScene(world);rtcReleaseDevice(dev);','rtcCommitScene(world);first=false;')
tr=tr.replace('auto m=sets[r.hit.geomID].mat[id];','auto m=(r.hit.geomID<3?permanent[r.hit.geomID]:sets[r.hit.geomID-3]).mat[id];')
tr=tr.replace('else if(rtcGetGeometry(world,3)) rtcDetachGeometry(world,3);','else for(int i=3;i<6;i++)if(rtcGetGeometry(world,i))rtcDetachGeometry(world,i);')
tr=tr.replace(' V q=p+n*bias;', ' V q=p+n*min(.00043f,bias);')
tr=tr.replace(' V fill=amb*c;', ''' V fill=amb*c;''')
tr=tr.replace(' V a=c*(amb+solar*lit);',''' 
 // Soft camera-side bounce from the rug and pale wall opposite the seats.
 float key=.42f+.63f*sat(n.dot(V(-.42,.61,.65)));
 if(lobby){
   amb=amb+V(.29,.265,.22)*key+V(.17,.18,.24)*sat(n.z);
   solar=solar*.65f;
 }else{
   amb=amb+V(.175,.194,.25)*key;
   solar=solar*(afternoon?.76f:.88f);
   if(afternoon) amb=amb*V(1.07,.99,.95);
 }
 if(k==30)amb=amb+V(.128,.122,.133);
 V a=c*(amb+solar*lit);''')
tr=tr.replace('if(!(flags&2)) surfaces(k,c,n,p);','if(!(flags&2)){detail(k,c,n,p); surfaces(k,c,n,p);}')
tr=tr.replace('if(k==GLASS&&depth<2){','''if(k==GLASS&&depth<2&&c.x>.9f){
    V inside=shade(p-n*bias,d,depth+1);
    return inside*.87f+refl*(.083f+.43f*f);
 }
 if(k==GLASS&&depth<2){''')
(b/'engine.h').write_text(Path('../../lib/cinema/engine.h').read_text().replace('#include "tracer.h"','Mesh permanent[3];\nvoid detail(int&,V&,V&,V);\n#include "tracer.h"'))
(b/'tracer.h').write_text(tr)
