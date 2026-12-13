// World noise, decoupled from mesh emission order.
constexpr int masonry=24,paving=25,roots=26,velvet=27,amber=28,herb=29;
float fieldNoise[128*128*128];
void initNoise(){
 unsigned old=seed;seed=917;for(auto &v:fieldNoise)v=R();seed=old;
}
inline float noise(V p){
 int x=floor(p.x),y=floor(p.y),z=floor(p.z);
 float dx=smooth(p.x-x),dy=smooth(p.y-y),dz=smooth(p.z-z);
 auto a=[&](int j,int k){
  float *q=fieldNoise+(((k&127)*128+(j&127))*128);
  return mix(q[x&127],q[(x+1)&127],dx);
 };
 return mix(mix(a(y,z),a(y+1,z),dy),mix(a(y,z+1),a(y+1,z+1),dy),dz);
}
float fbm(V p,int n=5){
 float f=0,w=.516;
 for(int i=0;i<n;i++){
  f+=noise(p)*w;w*=.5;
  p=V(p.y*1.78f-p.z*.96f,p.z*1.78f+p.y*.96f,p.x*2.02f)+V(19,5,27);
 }
 return f;
}
float remap(float a,float b,float x){return smooth(sat((x-a)/(b-a)));}
float sq(float x){return x*x;}
V clampV(V a,float l,float h){return V(clamp(a.x,l,h),clamp(a.y,l,h),clamp(a.z,l,h));}
V directSun(5.5f,3.82f,2.18f);
struct LightCell{V skylit[6],bleed[6],cloud[6],returnSky[6];};
constexpr int GX=64,GY=39,GZ=78;
constexpr float pitch=.366f;
const V anchor(-11.5,-.23,-14.45);
vector<LightCell> cells;
constexpr int cellCount=GX*GY*GZ;
const V axes[]={X,-X,Y,-Y,Z,-Z};
bool leafMat(int k){return k==LEAF||k==herb||k==amber||k==35||k==36;}
struct Hit{
 float t;V normal;M mat; unsigned face;float u,v;
 bool find(V p,V d,float cap=180,unsigned mask=3){
  RTCRayHit r{};r.ray=ray(p,d,cap,mask);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&r);
  t=r.ray.tfar;
  if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return false;
  normal=V(r.hit.Ng_x,r.hit.Ng_y,r.hit.Ng_z).unit();
  if(normal.dot(d)>0)normal=-normal;
  face=r.hit.primID;u=r.hit.u;v=r.hit.v;mat=sets[r.hit.geomID].mat[r.hit.primID];return true;
 }
};
bool cloudy(){return flags&128;}
V greySky(V d){
 return V(1.37,1.52,1.63)*(.536f+.548f*sat(d.y));
}
// Split the unoccluded sky and incident diffuse transport into six cosine lobes.
// The V08 grid is sampled at the first visible surface for higher-order transport.
void bake(int count){
 cells.resize(cellCount);
 #pragma omp parallel for schedule(dynamic,128)
 for(int i=0;i<cellCount;i++){
  V p=anchor+V(i%GX,(i/GX)%GY,i/(GX*GY))*pitch;
  auto &b=cells[i];
  seed=(i+191)*3781122731u;R();R();float phase=R()*TAU;
  for(int s=0;s<count;s++){
   float y=(s+.5f)*2/count-1;
   V d=disk(phase+s*2.399963f)*sqrtf(1-y*y)+Y*y;
   Hit h;V open,bounce,soft,returnSky;
   if(!h.find(p,d,38,1)){
    soft=greySky(d);
    open=mix(V(.39,.48,.56),V(.27,.48,.8),sat(d.y));
   }else{
    V n=h.normal,q=p+d*h.t+n*.004;
    float lit=leafMat(h.mat.k)?.55f:fabsf(n.dot(sun))*float(n.dot(sun)>0);
    if(lit>0&&blocked(q,sun,70))lit=0;
    // Independent diffuse environment. One extra cosine-weighted sky
    // visibility ray at the first hit. No solar term or daylight cache.
    V out=(n+ball()).unit();
    returnSky=h.mat.c*(V(.134f,.148f,.152f)+(blocked(q,out,43)?V():greySky(out)))*.84f;
    V low=indirect(q+n*.25f);
    bounce=h.mat.c*(directSun*lit+low*1.25f+V(.12,.16,.22)*sat(n.y+.37f));
   }
   for(int k=0;k<6;k++){
    float w=max(0.f,d.dot(axes[k]))*4.f/count;
    b.cloud[k]=b.cloud[k]+soft*w;b.returnSky[k]=b.returnSky[k]+returnSky*w;
    b.skylit[k]=b.skylit[k]+open*w;b.bleed[k]=b.bleed[k]+bounce*w;
   }
  }
 }
 FILE *f=fopen("direction.bin","wb");if(!f||fwrite(cells.data(),sizeof(LightCell),cellCount,f)!=cellCount)exit(4);fclose(f);
}
void loadField(){
 cells.resize(cellCount);
 FILE*f=fopen("direction.bin","rb");if(!f||fread(cells.data(),sizeof(LightCell),cellCount,f)!=cellCount)exit(4);fclose(f);
}
V ambient(V p,V n,V geo){
 V s=(p+geo*.23f-anchor)/pitch;
 int x=floor(s.x),y=floor(s.y),z=floor(s.z);
 V open,bleed;
 if(x<0||x>=GX-1||y<0||y>=GY-1||z<0||z>=GZ-1)return V(.22,.31,.46)*(.65f+.38f*n.y);
 float u=s.x-x,v=s.y-y,w=s.z-z;
 int a=n.x<0,b=2+(n.y<0),c=4+(n.z<0);
 for(int i=0;i<8;i++){
  int I=i&1,J=i>>1&1,K=i>>2;
  const auto &q=cells[x+I+GX*(y+J+GY*(z+K))];
  float weight=(I?u:1-u)*(J?v:1-v)*(K?w:1-w);
  auto lobe=[&](const V *t){
   if(flags&32)return (t[0]+t[1]+t[2]+t[3]+t[4]+t[5])/6;
   return t[a]*sq(n.x)+t[b]*sq(n.y)+t[c]*sq(n.z);};
  open=open+lobe(cloudy()?q.cloud:q.skylit)*weight;
  bleed=bleed+lobe(cloudy()?q.returnSky:q.bleed)*weight;
 }
 if(cloudy())return open+V(.065,.072,.082)+((flags&8)?V():bleed);
 return open*.77f+V(.017,.024,.039)+((flags&8)?V():bleed*.85f+indirect(p+geo*.28f)*.38f);
}
