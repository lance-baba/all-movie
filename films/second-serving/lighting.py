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
# Keep the kitchen BVH across frames. Embree uses IDs 3..5 for actors.
tr=tr.replace('auto dev=rtcNewDevice("threads=4");world=rtcNewScene(dev);','''static auto dev=rtcNewDevice("threads=4");
 static bool first=true;
 if(first){world=rtcNewScene(dev);rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);}
 else if(rtcGetGeometry(world,3)) rtcDetachGeometry(world,3);
 ''').replace('rtcAttachGeometryByID(world,g,i);','rtcAttachGeometryByID(world,g,i+(first?0:3));').replace('rtcCommitScene(world);rtcReleaseDevice(dev);','rtcCommitScene(world);first=false;')
tr=tr.replace('auto m=sets[r.hit.geomID].mat[id];','auto m=(r.hit.geomID<3?permanent[r.hit.geomID]:sets[r.hit.geomID-3]).mat[id];')
tr=tr.replace(' V a=c*(amb+solar*lit);',''' V a=c*(amb+solar*lit);
 if(p.y>.91f && p.y<1.94f && fabs(p.x)<1.24f && fabs(p.z)<.82f){
  float skyFill=.086f+.18f*sat(n.dot(V(.43,.63,.62)));
  a=a+c*(V(.95,1,1.09)*skyFill+V(1,.69,.42)*(.15f*sat(-n.y)));
  if(k==SKIN||k==WOOL) a=a+c*.064f;
  float dapple=1.f;
  if(p.y>.938f&&p.y<1.89f){
    float face=sat(n.dot(V(-.66,.57,.49)));
    dapple=.68f+.41f*face+.09f*sat(n.y);
    a=a*dapple;
    if(k==METAL)a=a*.64f;
    if(k==PLAIN&&c.x>.38f)a=a*(.84f+.15f*face);
  }
  if(k==METAL) a=a+V(.26,.32,.41)*powf(sat(n.dot(V(-.5,.33,.8))),16);
 }'''.replace('k==SKIN||k==WOOL','k==30||k==28'))
tr=tr.replace(' V q=p+n*bias;', ' V q=p+n*min(.00043f,bias);')
(b/'tracer.h').write_text(tr)
(b/'engine.h').write_text(Path('../../lib/cinema/engine.h').read_text().replace('#include "tracer.h"','Mesh permanent[3];\n#include "tracer.h"'))
# The previous episode only moved opaque objects. Detach last frame's transparent
# and emissive geometry too before replacing the three live buffers.
tr=tr.replace('else if(rtcGetGeometry(world,3)) rtcDetachGeometry(world,3);','else for(int i=3;i<6;i++)if(rtcGetGeometry(world,i))rtcDetachGeometry(world,i);')
(b/'tracer.h').write_text(tr)
