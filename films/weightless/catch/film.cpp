#include "layout.inc"
#include "shots.h"
#include <cassert>
#include <cstring>
#include <random>
struct Field {
 int w,h;float dt,first;
 struct Texel{unsigned char c[4];unsigned short z;};
 vector<Texel> map;
 void load(int id){
  auto f=fopen(("bg"+to_string(id)).c_str(),"rb");assert(f);
  fread(&w,4,1,f);fread(&h,4,1,f);fread(&dt,4,1,f);fread(&first,4,1,f);
  map.resize(w*h);assert(fread(map.data(),sizeof(Texel),w*h,f)==w*h);fclose(f);
 }
 int locate(V d,float &x,float &y){
  x=clamp(d.x/sqrtf(d.y*d.y+d.z*d.z)/dt+w*.5f-.5f,0.f,w-1.01f);
  y=clamp((atan2f(-d.y,-d.z)-first)/dt-.5f,0.f,h-1.01f);
  int i=x,j=y;x-=i;y-=j;return i+j*w;
 }
 V tap(V d,V drift){
  float a,b;
  int i=locate(d,a,b);
  if(drift.dot(drift)>0){
   float z=map[i].z*.002f;z=z*z;
   V p=drift+d*(max(20.f,z-drift.dot(d)));
   i=locate(p,a,b);
   float tz=map[i].z*.002f;
   if(abs(tz*tz-z)<z*.17f)i=locate(drift+d*max(20.f,tz*tz-drift.dot(d)),a,b);
  }
  auto read=[&](int k){auto q=map[k].c;V c=V(q[0],q[1],q[2])/255;return c*c*q[3];};
  return mix(mix(read(i),read(i+1),a),mix(read(i+w),read(i+w+1),a),b);
 }
} atlas[7];
Shot s;
int W,H,strata;
float focal;
V axisX,axisY;
V rayAt(float x,float y){return (axisX*((x-W*.5f)/focal)+axisY*((H*.5f-y)/focal)-Z).unit();}
V skyDir(V d){return V(d.x,d.y*cosf(s.down)+d.z*sinf(s.down),d.z*cosf(s.down)-d.y*sinf(s.down));}
V ocean(V dir){
 float t=s.t,h=dir.y;
 V port=atlas[6].tap(dir,{});
 if(h>.002)return port;
 float z=s.waterY/max(.0001f,-h);
 float px=dir.x*z,pz=z*dir.z,x=px+.76f*t,f=pz-10*(t-18);
 // Advected wind waves. Remove wave numbers beyond the projected footprint.
 float sx=0,sz=0,mass=0,amp=.104,fr=.73;
 for(int i=0;i<6;i++){
  float a=cosf(5.13*i+.59),b=sinf(5.13*i+.59);
  float p=x*fr*a+f*fr*b+sin(.81*fr*f*a+.67*fr*x*b-1.44*t);
  float w=amp*remap(350,55,fr*z)*(.24+.76*remap(91,6,z));
  sx+=a*w*cosf(p);sz+=b*w*cosf(p);mass+=w*sin(p);
  fr*=2.46;amp*=.796;
 }
 float fine=remap(36,4,z);
 float chop=fb(x*7.3,f*13.6,4);
 sx+=fine*.48*(chop-.5);sz+=fine*.35*(fb(x*11.6+7,f*17,4)-.5);
 V n=V(sx,1,sz).unit();float mu=sat(-n.dot(dir));
 V r=dir+n*(2*mu);
 V reflected=atlas[6].tap(V(r.x,abs(r.y)*.75,r.z),{});
 float spec=powf(sat(r.dot(V(-.27,.24,-.932).unit())),1170);
 float wake=remap(1.2,0,abs(abs(px)-.67-.21*max(0.f,4+pz)))*remap(7,1,z);
 float shadow=remap(2.15,0,abs(px))*remap(3,0,abs(pz+4));
 V c=mix(V(.003,.043,.086),V(.01,.248,.234),sat(.28+mass*1.5+.41*chop))*(1-.59*shadow);
 c=mix(c,reflected*.61f,.031+.86*powf(1-mu,4.34f));
 c=c+V(1,.81,.59)*(15*spec);
 float foam=fb(x*5.12,f*6.43,4)+.66*chop+.3*mass;
 c=mix(c,V(.61,.88,1.1),remap(.89,1.49,foam)*wake);
 if(z<15){
  V o=eye+V(dir.x,h*cosf(s.down)-dir.z*sinf(s.down),dir.z*cosf(s.down)+h*sinf(s.down))*z;
  V l=V(r.x,r.y*cosf(s.down)-r.z*sinf(s.down),r.z*cosf(s.down)+r.y*sinf(s.down)).unit();
  Hit m;
  if(m.find(o,l,18))c=mix(c,m.mat.c*.26f,.41);
 }
 V horizon=atlas[6].tap(V(dir.x,.041+.226*abs(mass)+.036*chop,dir.z),{});
 V farLight=mix(V(.108,.251,.304),horizon*.38f,.48f+.21f*chop);
 c=mix(c,farLight,remap(30,228,z));
 return mix(c,port,remap(-.005,.001,h));
}
V groundLight(V d){
 V ray=skyDir(d);V c=atlas[s.env].tap(ray,s.drift);
 if(s.cut==9&&s.water>0&&s.water<1&&ray.y>-.65){
  // Switch to the lower camera above the approaching horizon before it enters the image.
  if(ray.y>-.29f)return ocean(ray)*.679f;
  c=mix(c,ocean(ray),remap(-.65,-.29,ray.y));
 }
 if(s.water>.001f){
   V q;
   if(ray.y>0)q=ocean(ray);
   else{
    for(int k=0;k<4;k++){
     V b=skyDir(V(((k&1)-.5f)*.58f/focal,((k>>1)-.5f)*.58f/focal,0));
     q=q+ocean(ray+b)*.25f;
    }
   }
   float warm=remap(20.15,22.57,s.t);
   q=q*mix(V(1),V(1.29,.83,.69),warm)+V(1,.41,.13)*(.25*warm);
   c=mix(c,q,s.water);
  }
 float key=s.env==5?.66f:.679f;
 c=c*key;
 V cold=mix(c,V(lum(c)),.52f)*V(.295,.409,.588);
 return mix(c,cold,s.tint);
}
// Participating storm cell, marched in a moving 3D noise volume.
V storm(V d){
 float trans=1,t=s.t;
 V start=V(3*t,-6*t,t*4);V acc;
 float flash=s.light;
 for(int i=0;i<20&&trans>.025;i++){
  float r=3.5f+i*2.35f;
  V p=start+d*r;
  float rho=fbm(p*.061f,5);
  float density=remap(.345,.716,rho);
  if(density<.006)continue;
  float k=1-expf(-density*.36f);
  float sunward=fbm((p+V(-2,4,-2))*.061f,4);
  float lit=remap(.66,.31,sunward);
  float g=.46+.81*sat(d.y+.4);
  V light=mix(V(.021,.043,.082),V(.49,.59,.71),lit*g)*(.37+.88*lit);
  acc=acc+light*(trans*k*(1+.93*flash));trans*=1-k;
 }
 return acc+V(.233,.31,.39)*trans;
}
RTCDevice device;
void makeScene(){
 auto &m=sets[0];m.tri.clear();m.mat.clear();F={};
 stepSize=12;scene=3;flags=0;sun=s.beam;
 for(Body* a:{&s.dad,&s.girl}){
  if(!a->young&&s.single)continue;
  who=a;walker({a->p,0,0,0,.62f+.18f*sinf(a->t*3),.38f,a->t*1.77f});
 }
 averageNormals();world=rtcNewScene(device);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);
 auto g=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
 size_t n=m.tri.size();
 rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,m.tri.data(),0,12,n*3);
 auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
 for(size_t i=0;i<3*n;i++)idx[i]=i;
 rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,0);rtcReleaseGeometry(g);rtcCommitScene(world);
}
vector<V> plate;
vector<float> depth;
void streak(float x,float y,float dx,float dy,float radius,V c,float alpha,float z=0){
 int xmin=max(0,int(min(x,x+dx)-radius-1)),xmax=min(W-1,int(max(x,x+dx)+radius+1));
 int ymin=max(0,int(min(y,y+dy)-radius-1)),ymax=min(H-1,int(max(y,y+dy)+radius+1));
 float v=1/max(.0001f,dx*dx+dy*dy);
 for(int j=ymin;j<=ymax;j++)for(int i=xmin;i<=xmax;i++){
  int k=i+W*j;if(z>depth[k])continue;
  float u=sat(((i-x)*dx+(j-y)*dy)*v),a=i-x-u*dx,b=j-y-u*dy;
  float vis=remap(radius+.62,0,sqrtf(a*a+b*b));
  plate[k]=mix(plate[k],c,sat(alpha*vis));
 }
}
void effects(){
 float t=s.t,r=H/960.f;
 if(s.light>.025){
  seed=419;
  for(int k=0;k<3;k++){
   float x=W*(t>5?(k==0?.79:.82):(k==0?.27:.29)),y=k==0?-1.f:H*.137f;
   for(int j=0;j<56;j++){
    float dx=R(-10,10)*r+(k-1)*r*2.28f+(t>5?-1.29:0),dy=R(.7,9)*r;
    for(float rad:{11.f,3.5f,1.f})streak(x,y,dx,dy,rad*r,V(2.67,4.28,6.8),s.light*(k?.39:1)*(rad>5?.033:rad>2?.21:.97),800);
    x+=dx;y+=dy;
   }
  }
 }
 seed=1177;
 for(int i=0;i<580;i++){
  float a=R(),speed=.27f+1.32f*a*a,baseX=R(-.3,1.3),baseY=R(-.25,1.25),q=R(.2,.52);
  float vel=t<3?-.55f:1.f;
  float dx=t>=7&&t<10?.56f:t>=18?.32f:.11f;
  float x=(fmodf(50+baseX+speed*dx*t,1.6)-.3)*W,y=(fmodf(73+baseY-vel*speed*t,1.5)-.25)*H;
  float span=(s.cut==4?13:4)*speed*r;
  float alpha=s.rain*(.058+.047*a)*q;
  if(t>19.65){
   float water=pulse(t,20.74,.84)*ease(t,19.65,20.18);
   x=(i%2?1.f:-1.f)*W*(.27+.21*baseX)+W*.5;
   y=H*(1.04-.32*baseY+.15*sinf(15*t+i));
   alpha=water*q;span=2*speed*r;dx=i%2?.55f:-.55f;
  }
  if(alpha>.002)streak(x,y,dx*span,-vel*span,(.27+.65*a)*r,V(.93,1.24,1.66),alpha,.31+6*(1-a));
 }
}
void frame(float t){
 s=Shot();s.block(t);makeScene();
 eye=s.view+Z*s.dep;focal=H*.966f;
 axisX={cosf(s.roll),sinf(s.roll),0};axisY={-sinf(s.roll),cosf(s.roll),0};
 if(!s.single&&s.dad.grip>.999f)assert((centerHand[0]-centerHand[1]).len()<.05f);
 if(!s.single)fprintf(stderr,"%.3f shot%d contact %.4f stretch %.3f %.3f\n",t,s.cut,(centerHand[0]-centerHand[1]).len(),errors[0],errors[1]);
 int w=W/4+2,h=H/4+2;
 vector<V> cloud(w*h);
 if(s.mist>0){
  #pragma omp parallel for schedule(dynamic,4)
  for(int j=0;j<h;j++)for(int i=0;i<w;i++)cloud[j*w+i]=storm(rayAt(4*i+.5f,4*j+.5f));
 }
 plate.resize(W*H);depth.assign(W*H,10000.f);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=i+j*W;seed=19337391u*(1+k);
  V d=rayAt(i+.5f,j+.5f);
  V bg=groundLight(d);
  if(s.mist>0){
   int n=i/4+w*(j/4);
   V c=mix(mix(cloud[n],cloud[n+1],i%4*.25f),mix(cloud[n+w],cloud[n+w+1],i%4*.25f),j%4*.25f);
   bg=mix(bg,c,s.mist);
  }
  V col;Hit h0;
  if(h0.find(eye,d,80)||h0.find(eye,rayAt(i+.12,j+.12),80)||h0.find(eye,rayAt(i+.88,j+.88),80)){
   int S=strata;
   depth[k]=h0.t;
   for(int y=0;y<S;y++)for(int x=0;x<S;x++){
    V dir=S==1?d:rayAt(i+(x+R())/S,j+(y+R())/S);
    Hit h1;
    if(!h1.find(eye,dir,80)){col=col+bg;continue;}
    V c=shade(eye,dir),n=normalAt(h1.face,h1.u,h1.v,dir,h1.normal);
    float r=1-sat(-dir.dot(n)),rim=powf(r,2.8f);
    V indirectSky=mix(V(.235,.243,.293),V(.193,.139,.146),float(s.env==5));
    V fill=h1.mat.c*indirectSky;
    V rimCol=s.env==5?V(1,.43,.12):V(.63,.79,1);
    c=c*(s.env==5?.29f:.31f)+fill*.84f+rimCol*(rim*(.098f+sat(n.dot(sun))*(s.env==5?1.61f:.63f)));
    c=c+V(.014,.017,.024)*sat(n.y+.65);
    col=col+mix(c,bg,sat((h1.t-4)*.022f+s.mist*.051));
   }
   col=col/float(S*S);
  }else col=bg;
  float vign=1-.36f*(sq((i-W*.5f)/W)+sq((j-H*.5f)/H))*2;
  if(s.cut==0||s.cut==6||s.cut==8){
   // Short-focus macro lens. Depth-separated peaks and the sea stay out of focus.
   if(depth[k]>75){
    V q;
    for(int a=0;a<10;a++){
     float phi=a*2.4f,rr=sqrtf(a+.5f)*.0021f;
     q=q+groundLight((d+V(cosf(phi)*rr,sinf(phi)*rr,0)).unit());
    }
    col=mix(col,q*.1f,.83);
   }
  }
  if(s.mist>.4&&s.cut==4)col=col*(.73f+.26f*sat(2*d.y+.8f));
  if(s.cut==4||s.cut==3||s.cut==5){
   float mask=pulse(t,6.98,.369)+pulse(t,9.87,.452)+.42*pulse(t,8.68,.327);
   V point=V(2.2*d.x-.79*t,3.17*d.y-3*t,t*1.2);
   float mist=remap(.35,.77,fbm(point,5));
   col=mix(col,V(.52,.68,.86),mask*mist*.93f);
  }
  V flare=V(.43,.65,1)*(s.light*(.13f+1.35f*pulse(d.x,t>5?.17:-.11,.22)*pulse(d.y,.29,.45)));
  plate[k]=mix(col+flare,V(.841,1.03,1.28),s.haze)*vign;
 }
 effects();scatter(plate,W,H);
 vector<unsigned char> pix(W*H*3);
 #pragma omp parallel for
 for(int i=0;i<W*H;i++){
  V c=plate[i];
  c=V(film(c.x),film(c.y),film(c.z));c=mix(V(lum(c)),c,1.065f);
  seed=3173197103u*(i+1);float gr=(R()+R()-1)*2.25f;
  int k=i*3;for(float v:{c.x,c.y,c.z})pix[k++]=clamp(int(255*powf(sat(v),.4545f)+gr+.5f),0,255);
 }
 if(s.cut==9||s.cut==10){
  float clearance=1e6;
  for(auto v:sets[0].tri)clearance=min(clearance,skyDir(v.a-eye).y+s.waterY);
  fprintf(stderr,"surface %.3f %.3f\n",t,clearance);
 }
 fwrite(pix.data(),1,pix.size(),stdout);rtcReleaseScene(world);
}
int main(int argc,char **argv){
 device=rtcNewDevice("threads=4");initNoise();
 for(int i:{2,4,5,6})atlas[i].load(i);
 W=atoi(argv[1]);H=16*W/9;strata=atoi(argv[2]);assert(W%36==0&&H%4==0);
 double begin=omp_get_wtime();int n=0;
 if(argc==6&&string(argv[3])=="sequence"){
  for(int i=atoi(argv[4]);i<atoi(argv[5]);i++,n++)frame((i+.5f)/24);
 }else for(int j=3;j<argc;j++,n++)frame(atof(argv[j]));
 fprintf(stderr,"%d frames in %.2f seconds\n",n,omp_get_wtime()-begin);rtcReleaseDevice(device);
}
