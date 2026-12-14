// A local ramp rig, in metres and seconds. Optional arguments are pin distance,
// hinge-to-lip length, and time multiplier. Refit the mounts for new equipment.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace std;
float sat(float x){return min(1.f,max(0.f,x));}
float smooth(float x){return x*x*(3-2*x);}
float opening(float t){
 float u=sat((t-.116f)/2.205f);
 float settle=max(0.f,t-2.321f);
 return .47f-.448f*smooth(u)-.009f*sinf(34*settle)*expf(-10*settle);
}
struct Rig {
 float pin=2.32f, lip=3.436f, speed=1, reach=.984f, height=3.811f, offset=.322f;
 struct Sample{float tilt,len,tipY,tipZ;int red,green;};
 Sample at(float sec)const{
  float t=sec*speed, a=opening(t), y=sinf(a), z=cosf(a);
  float dy=height-pin*y, dz=reach+pin*z;
  return {a,sqrtf(offset*offset+dy*dy+dz*dz),lip*y,lip*z,t<2.40f,t>=2.49f};
 }
};
int main(int argc,char**argv){
 Rig r;
 if(argc>1)r.pin=atof(argv[1]);
 if(argc>2)r.lip=atof(argv[2]);
 if(argc>3)r.speed=atof(argv[3]);
 if(!(r.lip>r.pin&&r.pin>0&&r.speed>0&&r.speed<=8))return 1;
 puts("frame,tilt_radians,mount_to_pin_m,lip_y_m,lip_z_m,red,green");
 for(int i=0;i<72;++i){
  auto p=r.at(i/24.f);
  printf("%d,%.7f,%.7f,%.7f,%.7f,%d,%d\n",i,p.tilt,p.len,p.tipY,p.tipZ,p.red,p.green);
 }
}
