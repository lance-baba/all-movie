#include "model.h"
#include "rig.h"
#include "tone.h"
#include "props.h"
#include "scenes.h"
#include "space.h"
RTCDevice dev;
RTCScene world;
constexpr int steps=17;
vector<Face> verts[3][steps];
unsigned char letters[20][128][512];
void build(){
 world=rtcNewScene(dev);
 for(int i=0;i<3;i++){
  auto &s=sets[i];size_t n=s.tri.size();if(!n)continue;
  auto g=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
  int count=i?steps:1;rtcSetGeometryTimeStepCount(g,count);
  for(int h=0;h<count;h++){
   Pose f=pose(float(h)/(steps-1),i);
   auto &v=verts[i][h];v.resize(n);
   for(unsigned j=0;j<n;j++){auto a=s.tri[j];v[j]={f.pt(a.a),f.pt(a.b),f.pt(a.c)};}
   rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,h,RTC_FORMAT_FLOAT3,v.data(),0,12,3*n);}
  auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
  for(unsigned j=0;j<n*3;j++)idx[j]=j;
  rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,i);rtcReleaseGeometry(g);
 }
 rtcCommitScene(world);
}
RTCRay ray(V o,V d){return {o.x,o.y,o.z,.0004f,d.x,d.y,d.z,T,10000,~0u,0,0};}
float timeS,power,alarm,flux,blink,beamOn;
int mode,W,H;
V lamp,solar,fillLight;
void setup(float t){
 T=t;timeS=starts[shot-1]/24.f+secs*t;
 power=shot==32?1-ease(t,.24,.63):shot==37||shot==38?.25:1;
 alarm=(shot<=8||shot>=16&&shot<=22||shot==27)?.15+.85*powf(.5+.5*cosf(timeS*6.7),4):0;
 blink=shot==36?0:shot==39?ease(t,.124,.16)*(1-.92*ease(t,.195,.219)*(1-ease(t,.235,.266))):1;
 beamOn=shot==33?ease(t,.09,.34):shot>=34&&shot<=36?1:shot==39?.43:0;
 flux=.8+.2*cosf(timeS*13);
 fillLight=indoor?V(.102,.196,.27)*(.2f+.8f*power)+V(.087,.023,.008):V(.075,.138,.218);
 solar=indoor?V(.68,1.12,1.67)*power+V(.21,.11,.044):V(2.34,1.85,1.43);
 if(recall){solar=V(2.4,1.39,.67);fillLight=V(.35,.194,.103);}
 if(shot==32){power=1-ease(t,.094,.54);fillLight=fillLight*(power*.92f+.08f);solar=solar*(.06f+power*.94f);}
 if(shot==36||shot==39)solar=V(.25,.397,.596);
 if(shot==37||shot==38)solar=V(.04,.22,.32);
 lamp=V(.81,.042,.011)*alarm;
}
V paint(int k,V c,V p){
 if(k==20)return c*blink;
 if(k==21)return c*(shot==32?1-ease(T,.09f-p.z*.033f,.18f-p.z*.033f):power);
 if(k==22)return c*(.045f+alarm);
 if(k==23)return shot==21?mix(c,mint.c,ease(T,.13,.146)):c*(.25f+alarm);
 if(k==24)return c*(.012f+beamOn*(1.2f+.6f*flux));
 if(k>=30){
  int ix=(k-30)/7,j=(k-30)%7;
  int num=ix==0?0:ix==1?7:(shot==40&&T>.34f?3:2);
  // top middle bottom, upper L/R, lower L/R
  int bits=num==0?125:num==7?81:num==2?55:87;
  return bits&(1<<j)?c*.79f:V(.007,.024,.036);}
 return c;
}
struct Sample{V c;float depth;int id;};
Sample shade(Rig &cam,V d,int ix,int iy){
 RTCRayHit r{};r.ray=ray(cam.o,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&r);
 if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return {env(d),1.e4f,0};
 auto h=r.hit;int id=h.primID,g=h.geomID;
 auto m=sets[g].mat[id];int k=m.k;
 V n=V(h.Ng_x,h.Ng_y,h.Ng_z).unit();if(n.dot(d)>0)n=-n;
 V p=cam.o+d*r.ray.tfar;float z=cam.f.dot(d)*r.ray.tfar;
 V c=m.c;
 if(k==LIGHT||k>=20&&k<60)return {paint(k,c,p),z,g};
 if(k>=60){
  float u=h.u+h.v,v=h.v;
  // First triangle points along the width of the label, second is reversed.
  auto a=sets[g].tri[id];if(a.b.x<a.a.x){u=1-u;v=1-v;}
  float f=letters[k-60][int(sat(1-v)*127)][int(sat(u)*511)]/255.f;
  V base=(k==60||k==61||k==65+5&&shot>=16&&shot<=23)?orange.c:k==63||k==62?ivory.c:graphite.c;
  if(shot==37||shot==38)base=deep.c;
  if(shot==17||shot==21||shot==2||shot==40)base=rgb(0x081820);
  c=mix(base,c,f);k=CONCRETE;
 }
 V q=p;
 if(g){auto a=sets[g].tri[id];q=a.a+(a.b-a.a)*h.u+(a.c-a.a)*h.v;}
 float u=q.x+q.z*(.48f+abs(n.x)),v=q.y+.63f*q.z;
 float metal=k==METAL?.74f:k==GLASS?.95f:.19f;
 float noise=0;
 if(!(mode&1)&&k!=GLASS){
  float g1=N(u*8,v*8),g2=N(u*111,v*101),g3=N(u*37,v*1.8);
  noise=(g1-.5f)*.074f+(g2-.5f)*.135f;
  float worn=sat((g1+g2+g3*.32f-1.848f)*7);
  c=mix(c*(.67f+g2*.26f+g3*.24f),V(.077,.054,.039),worn*.94f);
  if(g2>.73f&&N(u*3,v*313)>.887)c=c*.61f;
 }
 float cosn=-n.dot(d),nl=max(0.f,n.dot(sun)),shine=0;
 if(nl>0&&!(mode&2)){
  auto s=ray(p+n*.001f,sun);rtcOccluded1(world,&s);
  if(s.tfar<0)nl*=.023f;
 }
 V refl=d+n*(2*cosn);
 float rim=1-cosn;rim*=rim;
 float spec=sat(refl.dot(sun));spec*=spec;spec*=spec;spec*=spec;
 shine=metal*nl*spec*spec*(.69f+spec*spec);
 V direct=solar*(nl*max(.1f,1+noise*2.34f)+shine*.43f);
 V a=c*(fillLight*(.97f+.37f*n.y)+direct)+solar*(shine*.36f);
 float hlight=sat(.57f*refl.y+.43f);hlight*=hlight;
 a=a+(V(.16,.32,.47)*hlight+V(.042,.053,.088))*(.16f+rim)*metal;
 if(k==GLASS){
  a=a*.46f+V(.06,.27,.49)*(.26f+rim*.71f)*blink;
  if(indoor)a=a+V(.43,.67,.95)*(power*sat(1-abs(refl.y-.54f)*41)*.52f);
 }
 if(!(mode&2)){
  if(indoor&&!recall&&shot!=2&&shot!=40){
    float y=sat(.76f-.29f*p.y);
    a=a*(.5f+.52f*sat(.86f-p.x*.32f)) + V(.019,.056,.082)*y*rim;}
  float edge=sat(.6f+refl.dot(V(.64,.28,.23)));
  a=a+(c+V(.041))*lamp*(edge*edge*(.5f+rim));
  if(shot==4||shot==18||shot==32||shot==27){
   float b=1-fabsf(remainderf(p.z-2.5f,2.6f))*.68f;
   a=a*(.41f+.59f*b)+V(.068,.165,.278)*(power*b*sat(-n.y));}
  if(beamOn>0)a=a+V(.022,.166,.28)*(beamOn*(.22+rim)*(.66f+.33f*flux));
  if((shot==39||shot==36)&&g)a=a+V(.03,.123,.21)*(blink*.65f/(1+6*(p-Y*.14f-Z*1.34f).len()));
 }
 if(!indoor)a=mix(a,V(.086,.137,.21),sat((z-8)*.0035f));
 return {a,z,g};
}
struct History{V c;float z;};
vector<History> hist[2];
vector<unsigned char> rgbout;
vector<V> glow,tmp;
void halo(int w,int h){
 for(int jump:{1,2,4,8,16}){
 #pragma omp parallel for
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int p=j*w+i;
  tmp[p]=glow[p]*.4f+(glow[j*w+max(0,i-jump)]+glow[j*w+min(w-1,i+jump)])*.3f;}
 #pragma omp parallel for
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int p=j*w+i;
  glow[p]=tmp[p]*.4f+(tmp[max(0,j-jump)*w+i]+tmp[min(h-1,j+jump)*w+i])*.3f;}
 }
}
void frame(float t,float prev,int iter,bool reset,int samples){
 setup(t);
 auto c=camera(t),last=camera(prev);
 auto &dst=hist[iter%2],&src=hist[1-iter%2];
 V delta[3];for(int g=0;g<3;g++)delta[g]=pose(prev,g).o-pose(t,g).o;
 float dx=fmodf(iter*.754877666f+.5f,1),dy=fmodf(iter*.569840296f+.5f,1);
 #pragma omp parallel for schedule(dynamic,6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int p=j*W+i;
  V v=c.f+(c.a*(i+dx-H)+c.b*(H*.5f-j-dy))*(c.h/H);
  Sample r=shade(c,v.unit(),i,j);
  V val=r.c;
  if(samples>1){
   for(int s=1;s<samples;s++){
    V u=v+(c.a*(fmodf(.5f+s*.754877f,1)-dx)+c.b*(dy-fmodf(.5f+s*.56984f,1)))*(c.h/H);
    val=val+shade(c,u.unit(),i,j).c;}
   val=val/samples;
  }
  if(!reset&&!(mode&4)){
   V w=(c.o-last.o+delta[r.id])+v*r.depth;
   float z=last.f.dot(w),scale=H/(z*last.h);
   float u=last.a.dot(w)*scale+H-.5f,b=H*.5f-last.b.dot(w)*scale-.5f;
   if(u>=0&&u<W-1&&b>=0&&b<H-1){
    int x=int(u),y=int(b);float a=u-x,h=b-y;
    auto ptr=&src[y*W+x];
    V q=mix(mix(ptr[0].c,ptr[1].c,a),mix(ptr[W].c,ptr[W+1].c,a),h);
    float err=abs(ptr[(a>.5f)+(h>.5f)*W].z-z);
    V dv=q-val;
    float accept=1/(1+dv.dot(dv)*.83f);
    float conf=err<.035f*z+.004f?(r.id?.48f:.71f):.035f;
    if(r.depth>9000||r.id==1&&shot==35)conf=0;
    val=mix(val,q,conf*(.46f+.54f*accept));
   }
  }
  dst[p]={val,r.depth};
 }
 int w=W/4,h=H/4;
 #pragma omp parallel for
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V a;for(int y=0;y<4;y++)for(int x=0;x<4;x++){
   V v=dst[(4*j+y)*W+4*i+x].c;
   a=a+v*sat((max(v.x,max(v.y,v.z))-.73f)*1.15f);}
  glow[j*w+i]=a*.0625f;}
 halo(w,h);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float x=(i-H)/float(H),y=(j-H*.5f)/float(H);
  int p=j*W+i;
  V v=dst[p].c;
  if(i>=14&&i<W-14&&j>=14&&j<H-14&&!(mode&2)){
    float z=dst[p].z,ao=0;
    auto pairOcclusion=[&](int k){
     float a=(z-dst[p+k].z)/z,b=(z-dst[p-k].z)/z;
     return sat((a+b)*82.f)*sat(1-3.1f*max(abs(a),abs(b)));};
    ao=pairOcclusion(4)+pairOcclusion(4*W)+pairOcclusion(8*W+8)+pairOcclusion(8*W-8)+pairOcclusion(13)+pairOcclusion(13*W);
    v=v*(1-.093f*ao);
  }
  v=(v+glow[j/4*w+i/4]*.25f)*(.92f-.26f*(x*x+y*y));
  float grain=(hash2(i+iter*21,j)-.5f)*2;
  int l=p*3;
  for(float f:{v.x,v.y,v.z})rgbout[l++]=clamp(int(tone(max(0.f,f))*255+.5f+grain),0,255);
 }
}
int main(int argc,char**argv){
 if(argc==1){skycache(true);return 0;}
 skycache(false);dev=rtcNewDevice("threads=4");
 FILE *f=fopen("type","rb");if(!f||fread(letters,1,sizeof letters,f)!=sizeof letters)return 3;fclose(f);
 W=atoi(argv[3]);H=W/2;int samples=atoi(argv[4]);mode=atoi(argv[5]);
 for(auto &h:hist)h.resize(W*H);
 rgbout.resize(W*H*3);glow.resize(W*H/16);tmp.resize(W*H/16);
 for(int id=atoi(argv[1]);id<=atoi(argv[2]);id++){
  double start=omp_get_wtime();
  make(id);build();
  int n=starts[id]-starts[id-1];
  int lo=argc>6?atoi(argv[6]):0,hi=argc>7?atoi(argv[7]):n-1;
  if(lo==-1)lo=hi=n/2;
  for(int i=lo;i<=hi;i++){
   frame(float(i)/(n-1),float(i-1)/(n-1),i,i==lo,samples);
   if(fwrite(rgbout.data(),1,rgbout.size(),stdout)!=rgbout.size())return 4;}
  fprintf(stderr,"shot %02d %d frames %.3f s\n",id,hi-lo+1,omp_get_wtime()-start);
  rtcReleaseScene(world);for(auto &s:sets){s.tri.clear();s.mat.clear();}
 }
}
