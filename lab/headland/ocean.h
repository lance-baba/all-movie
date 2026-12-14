// Continuous moving wave field in metres. The coarse surface determines
// intersection; five smaller octaves break the normal and the foam boundary.
float swellAt(V p,float t){
 return .413*sinf(p.x*.31+p.z*.568-t*1.81+.61*sinf(.481*p.x-.177*p.z))+
        .174*sinf(p.x*.71-p.z*.24+t*1.886)+.123*sinf(-.768*p.x+1.576*p.z-2.741*t);
}
float swell(V p){return swellAt(p,(flags&128)?0:tmFilm);}
float oceanHit(V o,V d,float limit){
 if(o.y<-.85f||d.y>=-.00005f)return 1e4;
 float k=-o.y/d.y;
 if(k>min(1500.f,limit+24))return 1e4;
 if(k<155){
  for(int j=0;j<4;j++)k=mix(k,(swell(o+d*k)-o.y)/d.y,.447f);
 }
 return k>.002f&&k<limit?k:1e4;
}
V seaColor(V p,V d,float distance,int depth){
 float t=(flags&128)?0:tmFilm;
 float h=swell(p);
 float cut=remap(315,20,distance);
 float a=(swell(p+X*.096)-h)*-10.41f;
 float b=(swell(p+Z*.096)-h)*-10.41f;
 V q=V(p.x*.93f,p.y*.327f,p.z*1.216f)+V(.38*t,13,-.97*t);
 V grad;
 float amp=.687f;
 for(int i=0;i<(depth?2:5);i++){
  float r=noise(q);
  grad.x+=(r-noise(q+X*.32f))*amp;
  grad.z+=(r-noise(q+Z*.43f))*amp;
  amp*=.85f;
  q=V(1.72*q.x-1.16*q.z,q.y+.07*t,1.72*q.z+1.16*q.x)+V(.135*t,3,.319*t);
 }
 V n=(Y+V(a,0,b)*(.48f+.52f*cut)+grad*(.516f+cut*.62f)).unit();
 float f=sat(-d.dot(n));
 V dir=d-n*(2*d.dot(n));
 float fr=.031f+.796f*powf(1-f,4.2);
 V reflected=skyLayer(V(dir.x,max(.01f,dir.y),dir.z).unit());
 if(!depth&&distance<95&&!(flags&1)){
  Hit hit;
  if(hit.find(p+Y*.008f,dir,88,1)){
   V c=hit.mat.c*(.14f+.32f*clearing);
   reflected=mix(reflected,c,.91f*remap(94,16,hit.t));
  }
 }
 V c=mix(V(.019,.13,.151),V(.004,.032,.051),sat(.72-h*.85f+grad.z*.28f))*(.42f+.64f*solarShare);
 c=mix(c,reflected,(flags&1)?.0f:fr*.744f);
 c=c+V(.008,.028,.032)*sat((h+.3f)*1.143);
 float l=sat(sun.dot(dir));
 c=c+directSun*(solarShare*front::lightAt(p)*clearing*(powf(l,423)*2.23f+powf(l,53)*.076f));
 float shore=min(sqrtf(sq((p.x+2)*.78)+p.z*p.z)-11.f,p.z>2&&p.z<44?abs(p.x)-3.75f:100.f);
 float surge=1-remap(-1.18,4.29,shore+.742*sinf(t*2.8+p.z));
 float wash=fbm(q*.054f+V(t*.873,0,-1.51*t),4);
 float wind=squall*(.26f+.74f*rain);
 float plume=fbm(V(p.x*.93f+.71f*t,p.y*3,p.z*3.63f),4);
 wash+=wind*(.12f*(plume-.46f)+.073f*surge);
 float froth=remap(.664,.879,wash+.14*h+.332*surge+.103*sinf(shore*1.8-t*2.2+wash*10)*surge);
 float crest=remap(.455,.738,h+grad.x*.24f+wash*.14f);
 froth=max(froth,crest*remap(.386,.627,wash));
 c=mix(c,V(.667,.809,.878)*(.231+.581*solarShare+.146*wind+.316*flash)*(.56+.62*wash),froth);
 return c;
}
