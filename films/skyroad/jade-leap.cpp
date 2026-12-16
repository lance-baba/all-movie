// Village timeline and optional extended performance.
#define JADE
#define JADE_PERFORMANCE
#define JADE_LEAP
#define FOREST_FOCUS
#define main originalMain
#include "main.cpp"
#undef main

int main(int argc,char**argv){
 if(argc<4)return 2;
 int w=atoi(argv[1]),samples=atoi(argv[2]),step=atoi(argv[3]);
 if(w<32||w%8||samples<1||step<1)return 2;
 scene=0;seed=5439;home();commit();dev=rtcNewDevice("threads=2");
 fprintf(stderr,"frame,shot,face_px,chin_px,visible,scene_time\n");
#ifdef SERENE
#ifdef BREEZE
#ifdef LOOM
 for(int i=0;i<288;i++){
#else
 for(int i=0;i<288;i+=step){
#endif

#else
 for(int i=96;i<288;i+=step){
#endif
#else
 for(int i=0;i<144;i+=step){
#endif
 T=(372+i)/24.f;
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
 seed=716;flash=0;first(T);
#ifdef LOOM
 swap(sets[0],sets[2]);if(i%step)continue;motion();
#else
 swap(sets[0],sets[2]);motion();
#endif

 V face=cranial.pt({0,0,-.096});
 V target,cam;float lens,roll;
 int shot=i<16?0:i<41?1:i<60?2:i<116?3:4;
 if(shot%2==0){
 // Running resolve, glance at the incoming ride, relief.
 float u=shot==0?i/16.f:shot==2?(i-41)/19.f:(i-116)/28.f;
 float yaw=shot==0?.68-.31*u:shot==2?.72+.32*u:.51-.42*u;
 float dist=shot==0?1.24:shot==2?1.35:1.44-.24*u;
 target=face+V(.078,-.028,0);
 cam=face+V(sin(yaw),shot==2?-.23:.06,-cos(yaw))*dist;
 lens=shot==2?.42:.387;roll=.023*sin(5*T);
 }else if(shot==1){
 float u=(i-16)/25.f;
 target=leapOrigin+V(.16,.88,0);
 cam=target+V(1.58+.29*u,.11-.71*u,-3.53);
 lens=.603;roll=.035-.12*u;
 }else{
 float u=(i-60)/56.f;
 float yaw=.49+.55*ease(0,1,u);
 target=leapOrigin+V(.31,.67,-.48);
 cam=target+V(sin(yaw),.32-.29*u,-cos(yaw))*(4.3+.19*sin(u*PI));
 lens=.69;roll=.093-.22*u;
 }
#ifdef SERENE
 if(i>=116&&i<156){
 float u=(i-116)/40.f,yaw=.48-.55*u;
 float dist=1.32+.64*ease(.28,1,u);
 target=face+V(.062,-.032-.12*u,0);
 cam=face+V(sin(yaw),.065-.14*u,-cos(yaw))*dist;
 lens=.426+.113*u;roll=.024*sin(PI*u);
 }else if(i>=156&&i<222){
 float u=(i-156)/66.f,yaw=.46+1.74*smooth(u);
 target=leapOrigin+V(0,1.31-.035*u,0);
 cam=target+V(sin(yaw),.046+.094*u,-cos(yaw))*(2.21+.84*u);
 lens=.592;roll=.046*sin(PI*u);shot=5;
 }else if(i>=222){
 float u=(i-222)/66.f,yaw=2.09+.78*smooth(u);
 target=leapOrigin+V(0,.88,-.24-.92*u);
 cam=target+V(sin(yaw),.24-.253*u,-cos(yaw))*(4.75+5.7*u*u);
 lens=.662;roll=.028*(1-u);shot=6;
 }
#endif
 camera(cam,target,roll,lens);
 focusLimit=(cam-face).len()+1.6;
 auto project=[&](float x,float y){
 V p=cranial.pt(atFace(x,y))-eye;
 return p.dot(rightV)/p.dot(dirV)*w/(2*fov);};
 int visible=0;
 for(float x:{-49.f,0.f,49.f})for(float y:{-56.f,0.f,55.f}){
 V v=cranial.pt(atFace(x,y))-eye;
 auto test=ray(eye,v.unit(),v.len());rtcOccluded1(world,&test);
 if(test.tfar>0)visible++;}
 fprintf(stderr,"%d,%d,%.3f,%.3f,%d,%.4f\n",i,shot,
 abs(project(contour(-28,1),-28)-project(-contour(-28,1),-28)),abs(project(contour(-78,1),-78)-project(-contour(-78,1),-78)),visible,T);
 draw(w,samples);
 }
}
