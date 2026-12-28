// Linear HDR lighting. Glass is traced separately from opaque sun blockers.
RTCScene world;
unsigned char textMap[64][256][1024];
void commit(){
 static auto dev=rtcNewDevice("threads=4");
 static bool first=true;
 if(first){world=rtcNewScene(dev);rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);}
 else for(int i=3;i<6;i++)if(rtcGetGeometry(world,i))rtcDetachGeometry(world,i);
 
 for(unsigned i=0;i<3;i++){
 auto &s=sets[i];size_t n=s.tri.size();if(!n)continue;
 fprintf(stderr,"%zu triangles\n",n);
 auto g=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
 rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,s.tri.data(),0,12,n*3);
 auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
 for(unsigned j=0;j<n*3;j++)idx[j]=j;
 if(!first)rtcSetGeometryBuildQuality(g,RTC_BUILD_QUALITY_LOW);rtcSetGeometryMask(g,i?2:1);rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,i+(first?0:3));rtcReleaseGeometry(g);
 }
 rtcCommitScene(world);first=false;
}
RTCRay ray(V a,V b,float maxd=10000,unsigned mask=3){
 return {a.x,a.y,a.z,.0006f,b.x,b.y,b.z,0,maxd,mask,0,0};
}
bool blocked(V p,V d,float end){auto r=ray(p,d,end,1);rtcOccluded1(world,&r);return r.tfar<0;}
#include "sunlight.h"
V sky(V d){
 if(scene==4)return orbit(d);
 float y=max(.001f,d.y),mu=sat(sun.dot(d));
 V c=mix(V(.81,1.22,1.62),V(.034,.247,.72),sat(powf(y,.57)*1.55f));
 float g=powf(mu,10);c=c+V(1,.84,.65)*(.55*g+3*powf(mu,120)+40*powf(mu,6000));
 if(y>.014f){
 float x=d.x/(y+.12f)*2.86f+12.8f,z=d.z/(y+.12f)*2.5f+32.7f;
 float wisp=N(x*4.5f,z*4.5f)*.069f+N(z*17,x*17)*.022f;x+=wisp;z+=wisp;
 float h=fb(x,z,8),w=smooth(sat((h-.512f)*5.2f))*sat((y-.014f)*20);
 float rim=sat((h-fb(x+sun.x*.18f,z+sun.z*.18f,5))*7+.45f);
 c=mix(c,V(.76,.91,1.17)+V(1,.93,.81)*(rim*1.48f+g),w);
 }
 return c;
}
float ripple(float x,float z){
 return N(x*1.3,z*5)*.4+N(x*3+z*.7,z*13)*.29+N(x*6-z*2,z*24)*.19+N(x*13,z*48)*.12;
}
V haze(V c,float l){if(scene!=2)return c;return mix(c,V(.57,.85,1.16),1-expf(-l*.00049f));}
V shade(V o,V d,int depth=0,int skip=0){
 RTCRayHit r{};r.ray=ray(o,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&r);
 if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return sky(d);
 float t=r.ray.tfar;V p=o+d*t,n=V(r.hit.Ng_x,r.hit.Ng_y,r.hit.Ng_z).unit();
 if(n.dot(d)>0)n=-n;
 const int id=r.hit.primID;
 auto m=(r.hit.geomID<3?permanent[r.hit.geomID]:sets[r.hit.geomID-3]).mat[id];V c=m.c;int k=m.k;
 if(k>=TYPE){
 float u=r.hit.u+r.hit.v,v=r.hit.v;
 if(id%2){u=1-u;v=1-v;}
 if(skip<5 && textMap[k-TYPE][int(sat(1-v)*255)][int(sat(u)*1023)]<128)
 return shade(p+d*.0005f,d,depth,skip+1);
 k=PLAIN;}
 if(k==LIGHT){if(!depth)guide={n,t,0,0,V(),V()};return haze(c,t);}
 float bias=max(.00085f,t*.00001f);
 V q=p+n*min(.00043f,bias);
 float x=p.x+abs(n.x)*p.z,z=p.z+p.y*(1-abs(n.y));
 if(!(flags&2)){detail(k,c,n,p); surfaces(k,c,n,p);}
 if(k==WATER||k==GLASS||k==FARGLASS||k==MIRROR){
 if(k==WATER){
 float a=ripple(x,z);
 n=V((ripple(x+.012,z)-a)*.53f,1,(ripple(x,z+.009)-a)*.49f).unit();
 }else{
 float a=sin(x*3.6f)*cosf(z*1.61f);
 n=(n+V(.009f*(N(x,z)-.5f),.002*a,.009f*(N(z,x)-.5f))).unit();}
 float f=powf(1-sat(-d.dot(n)),4);
 V b=d-n*(2*d.dot(n));
 V refl=(depth>=2||k==FARGLASS)?sky(b):shade(q,b,depth+1);
 if(k==FARGLASS){float h=sat(n.dot(sun));refl=refl*(.45f+.43f*h+.27f*sat(d.y*4));}
 if(flags&1)refl=V(.28,.42,.53);
 if(k==WATER){
 float hl=powf(sat(b.dot(sun)),1800);
 V lake=mix(V(.018,.245,.226),V(.006,.095,.109),sat(t*.062f));
 if(t<32&&blocked(q,sun,40))lake=lake*.35;
 return haze(mix(lake,refl,.125f+.82f*f)+V(16,14,10)*hl,t);}
 if(k==GLASS&&depth<2&&c.x>.9f){
    V inside=shade(p-n*bias,d,depth+1);
    return inside*.87f+refl*(.083f+.43f*f);
 }
 if(k==GLASS&&depth<2){
 V inside=shade(p-n*bias,d,depth+1);
 if(scene==4)return inside*.961f+refl*(.055f+.37f*f);
 return haze(refl*(V(.192,.268,.331)*c.y*1.69f+V(f*.41f))+inside*V(.47,.635,.683)*(1-f),t);}
 return haze(refl*c*(.88+.35*f)+c*.059,t);
 }
 float rough=.0f;
 if(!(flags&2)){
 if(k==ASPHALT||k==PAINT){
 float gr=N(x*227,z*227),g=N(x*44,z*44),patch=fb(x*2,z*2);
 if(k==PAINT&&gr+g*.55+patch*.9<.82f)c=rgb(0x4f4844);
 c=c*(.28f+.95f*gr+.45f*g)*(.39f+patch*1.08f);
 float line=fabs(fb(x*.84f,z*.9f)-.49f);
 if(line<.006f)c=c*(.37f+line*68);
 rough=(gr-.5f)*.4f;
 }else if(k==ROCK||k==CONCRETE||k==BARK||k==BRICK||k==WOOD){
 float a=k==WOOD?.68f:k==BARK?26.f:2.5f,b=k==WOOD?43.f:k==BARK?2.f:2.5f;
 float g=fb(x*a+p.y*.05f,z*b),grain=N(x*112,z*112);
 float s=k==CONCRETE?.79f:1.f;
 c=c*(1+s*((g-.5f)*1.29f+(grain-.5f)*.48f));rough=(grain-.5f)*.28f*s;
 if(k==CONCRETE&&fabs(n.y)<.1)c=c*(1-.32f*sat((.57f-fb(x*10,z*.71f))*4));
 if(k==ROCK)c=c*(.6f+.8f*sat(p.y*3))*V(.9+g*.25,.86+g*.26,.85+g*.2);
 }
 }
 float nl=n.dot(sun),cosv=sat(-d.dot(n));
 bool leaf=k==LEAF;
 float lit=leaf?(.231f+.57f*abs(nl)):sat(nl+rough);
 float visibility=lit>0?sunVisibility(leaf?p+sun*bias:q):0;
 float coeff=lit;
 lit*=visibility;
 V solar=scene==2?V(3.12,2.22,1.37):V(2.55,2.27,1.92);
 V amb=mix(V(.32,.285,.254),V(.34,.515,.724),sat(n.y*.65f+.47f));
 if(leaf){amb=V(.25,.36,.38);solar=solar*V(.96,.89,.69);}
 float ao=1;
 if(depth<2&&!(flags&4)){
  V w=(n+ball()).unit();
  ao=blocked(q,w,R(.28f,4.f))?.23f:(blocked(q,w,26)?.71f:1.09f);
  if(!depth&&!leaf&&blocked(q,(n+ball()).unit(),R(.02,.53)))ao*=.36f;
 }
 if(scene==3){amb=amb*V(.162,.218,.283);solar=V(6.3,4.01,2.07);}
 if(scene==4){amb=amb*V(.17,.235,.32);solar=V(3.65,3.85,4.14);}
 V fill=amb*c;
 amb=amb*ao;
 if(!(flags&8))amb=amb+indirect(p+n*(stepSize*.73f))*(scene==2?.52f:scene==3?1.58f:1.85f);
 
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
 V a=c*(amb+solar*lit);
 if(scene==4){
  for(int side:{-1,1}){
   V light=side<0?V(-1.42,2.68,1.19):V(1.18,2.19,2.15);
   V dir=light-p;float r=dir.len();
   dir=(dir+ball()*.146f).unit();
   float cosine=sat(n.dot(dir));
   if(cosine>0&&!blocked(q,dir,r-.22f)){
    V key=side==1?V(2.66,1.68,.81):V(.29,.54,.82);
    V halfv=(dir-d).unit();
    a=a+(c*cosine+V((k==METAL?.58f:.048f)*powf(sat(halfv.dot(n)),46)))*key/(.69f+r*r);
   }
  }
 }
 if(k==METAL){
 V b=d-n*(2*d.dot(n));
 V re=depth==0?shade(q,b,2):sky(b);
 if(flags&1)re=V(.28,.42,.53);
 a=a*.58f+re*c*.49f+solar*(lit*powf(sat(b.dot(sun)),90));
 }
 if(k==WOOD||k==PAINT||k==LEAF||k==ASPHALT)
 a=a+solar*(lit*(leaf?.13f:.06f)*powf(sat(n.dot((sun-d).unit())),25));
 if(!depth){
  V direct=c*solar*coeff;
  if(k==METAL){direct=direct*.58f+solar*(coeff*powf(sat((d-n*(2*d.dot(n))).dot(sun)),90));fill=fill*.58f;}
  guide={n,t,visibility,ao,direct,fill};
 }
 return haze(a,t);
}
// Single scattering through the actual window grilles.
V mist(V d){
 RTCRayHit h{};h.ray=ray(eye,d,30,1);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&h);
 float length=h.ray.tfar,ds=length/184,amount=0;
 for(int j=0;j<184;j++){
  V p=eye+d*((j+R())*ds);
  if(p.x>-5.9&&p.y<7.9&&!blocked(p,sun,24))amount+=ds;
 }
 return V(.010,.0064,.0028)*amount+V(.00044,.00076,.00125)*length;
}
float film(float x){return sat((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
void render(int W,int S,const char* file){
 int H=W/2;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360);
 vector<unsigned char> pixels(W*H*3);
 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 seed=(1+i+j*W)*3173197103u;
 V col;
 for(int k=0;k<S;k++)for(int h=0;h<S;h++){
 seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u); R();R();
 float u=(2*((i+(k+R())/S)/W)-1),v=.5f-(j+(h+R())/S)/H+shift;
 V d=(f+(a*u+b*v)*scale).unit();
 V c=shade(eye,d);col=col+V(min(6.f,c.x),min(6.f,c.y),min(6.f,c.z));
 }
 col=col*(exposure/(S*S));
 if(scene==3&&!(flags&16)){
  float px=(2*(i+.5f)/W-1)*scale,py=(.5f-(j+.5f)/H+shift)*scale;
  seed=(1+i+j*W)*3173197103u;
  col=col+mist((f+a*px+b*py).unit())*exposure;
 }
 col=V(film(col.x),film(col.y),film(col.z));
 float grey=col.dot({.24,.67,.09});
 col=mix(V(grey),col,1.035f);
 seed=(1+i+j*W)*2816233471u;
 float gr=(R()+R()-1)*1.8f;
 int k=(j*W+i)*3;
 for(float v:{col.x,col.y,col.z})pixels[k++]=clamp(int(255*powf(sat(v),.4545f)+gr+.5f),0,255);
 }
 auto out=fopen(file,"wb");fprintf(out,"P6\n%d %d\n255\n",W,H);fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
}
