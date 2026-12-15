#define main offline_render
#include "flight.cpp"
#undef main
int main(){
 landscape();commit();
 float lowest=100;int worst=-1;
 for(int frame=0;frame<1440;frame++){
 V pos=route(frame*.5f);
 for(int i=0;i<86;i++){
 float y=2.f*i/85-1;
 V dir=disk(2.39996*i)*sqrtf(1-y*y)+Y*y;
 RTCRayHit r{};r.ray=ray(pos,dir,10);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&r);
 if(r.hit.geomID!=RTC_INVALID_GEOMETRY_ID&&r.ray.tfar<lowest){lowest=r.ray.tfar;worst=frame;}
 }
 }
 printf("Minimum sampled clearance %.3f m at frame %d\n",lowest,worst);
 return lowest<.3;
}
