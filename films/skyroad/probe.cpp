#define main feature_main
#include "main.cpp"
#undef main
int main(int argc,char**argv){
 scene=atoi(argv[1]);seed=5439;
 if(scene==0)home();else buildRealm();
 commit();dev=rtcNewDevice("threads=1");
 V prev,oldright;
 float closest=1e7f,maxangle=0;int a=0,b=0;
 for(int i=0;i<durations[scene]*24;i++){
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
 T=i/24.f;seed=716;flash=0;
 if(scene==0)first(T);else fly();
 swap(sets[0],sets[2]);
 if(i){float angle=acosf(clamp(min(prev.dot(dirV),oldright.dot(rightV)),-1.f,1.f))*180/PI;if(angle>maxangle){b=i;maxangle=angle;}}
 prev=dirV;oldright=rightV;
 for(int j=0;j<86;j++){
 float y=j/42.5f-1;
 V d=disk(j*2.39996f)*sqrtf(sat(1-y*y))+Y*y;
 RTCRayHit r{};r.ray=ray(eye,d,30);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&r);
 if(r.hit.geomID!=RTC_INVALID_GEOMETRY_ID&&r.ray.tfar<closest){closest=r.ray.tfar;a=i;}}
 }
 printf("scene %d static clearance %.3f @%.3f s, largest view axis change %.2f degrees/frame @%.3f s\n",scene,closest,a/24.f,maxangle,b/24.f);
}
