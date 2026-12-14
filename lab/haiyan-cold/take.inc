enum Group {Sky,Sea,Land,Boat,Ramp,Beacon,Glass};
struct TagHit {int group,kind;};
thread_local TagHit primary;
void recordHit(const Hit &h){
 int k=h.mat.k;
 primary={k==SEA?Sea:k==LIGHT?Beacon:k==GLASS?Glass:
          h.face>=endHull&&k<TYPE?Land:
          h.face>=rampStart&&h.face<rampEnd?Ramp:Boat,k};
}
thread_local Hit cacheHit;
thread_local bool reuse=false;
inline bool intersect(Hit& h,V p,V d){
 if(reuse){h=cacheHit;reuse=false;return true;}
 return h.find(p,d,170);
}
#include "shader.inc"
#include <string>
constexpr int W=1600,H=W/2,P=W*H;
struct View {
 V o,f,a,b;float scale,focus;
 Frame ship;float theta;
 void set(){
  o=eye;f=(target-eye).unit();a=f.cross(Y).unit();b=a.cross(f);scale=tanf(fov*PI/360);
  focus=(target-eye).len();ship=shipPose;theta=::theta;
 }
 V direction(float x,float y)const{return (f+(a*((x/H)-1)+b*(.5f-y/H+shift))*scale).unit();}
};
View now,past;
struct Sample {V c;float z;int g;};
vector<Sample> hits(P),filtered(P);
vector<V> radiance(P),air(P);
vector<float> depths(P);
vector<unsigned char> rgbOut(P*3);
double tick(){return omp_get_wtime();}
int mode;
inline Sample trace(int k,int j,int i,float sx,float sy,unsigned idx,float lensx,float lensy){
 seed=((k+1)*3173197103u)^((idx+1)*2647529111u);R();R();R();R();
 V d=now.direction(i+sx,j+sy);
 V delta=(now.a*lensx+now.b*lensy)*aperture;
 d=(d*(now.focus/d.dot(now.f))-delta).unit();
 float z;
 V c=clampV(incoming(eye+delta,d,z),0,16);
 return {c,z,primary.group};
}
#include "resolve.inc"
#include "adaptive.inc"
void fogPass(){
 // Light shafts have finite support. Skip the filter outside the support.
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  seed=(1+k)*11715491u;
  air[k]=dust(now.direction(i+.5f,j+.5f),depths[k]);
 }
 static vector<char> active(P);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  bool valid=false;
  for(int x=max(0,i-3);x<=min(W-1,i+3);x++)valid|=air[j*W+x].x!=0;
  active[k]=valid;
 }
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  bool valid=false;
  for(int y=max(0,j-3);y<=min(H-1,j+3);y++)valid|=active[y*W+i];
  V fog;
  if(valid){
   float norm=0;
   for(int y=max(0,j-3);y<=min(H-1,j+3);y++)for(int x=max(0,i-3);x<=min(W-1,i+3);x++){
    int n=y*W+x;
    float w=expf(-.139f*(sq(x-i)+sq(y-j))-min(15.f,2*sq(depths[k]-depths[n])));
    fog=fog+air[n]*w;norm+=w;
   }
   fog=fog/norm;
  }
  radiance[k]=(radiance[k]+fog)*(exposure*(1-.256f*(sq((i+.5f)/H-1)+sq(.5f-(j+.5f)/H))));
 }
}
void finishFrame(string path){
 scatter(radiance,W,H);
 #pragma omp parallel for
 for(int k=0;k<P;k++){
  V c=radiance[k];float l=lum(c);
  c=mix(V(l),c,.888f);
  c=V(film(c.x),film(c.y),film(c.z));
  c=mix(V(lum(c)),c,1.04f);
  seed=(1+k)*2816233471u;float grain=(R()+R()-1)*2;
  int z=k*3;
  for(float v:{c.x,c.y,c.z})rgbOut[z++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 FILE *out=fopen(path.c_str(),"wbx");if(!out)exit(16);
 fprintf(out,"P6\n%d %d\n255\n",W,H);
 if(fwrite(rgbOut.data(),1,P*3,out)!=P*3||fclose(out))exit(17);
}
int main(int argc,char**argv){
 if(argc!=5)return 1;
 mode=atoi(argv[1]);int start=atoi(argv[2]),last=atoi(argv[3]);
 if(start<0||last<start||last>71)return 2;
 setID=5;scene=3;seed=4817;initNoise();sun=V(-.374593765f,-.915673614f,-.145675346f);stepSize=.63;
 auto load=[](const char*path,void*data,size_t n){
  FILE *f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);
 };
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 printf("frame,geometry,bvh,trace,refine,fog,rain,post,total,primaryShaded,history\n");
 for(int frame=start;frame<=last;frame++){
  double t=tick();geometry(frame);now.set();double a=tick();
  updateWorld(frame==start);double b=tick();
  samplePass(frame);double c=tick();refine(frame);if(mode>=2)adaptive(frame);if(mode==2||mode>=4)stabilize();double e=tick();
  fogPass();double f=tick();showers(radiance,depths,W,H,now.f,now.a,now.b,now.scale);double g=tick();
  finishFrame(string(argv[4])+"/"+to_string(frame)+".ppm");
  double h=tick();
  printf("%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%lld,%lld\n",frame,a-t,b-a,c-b,e-c,f-e,g-f,h-g,h-t,budget,used);fflush(stdout);
  past=now;
 }
 rtcReleaseScene(world);rtcReleaseDevice(device);
}
