// Re-evaluate the same set and poses at the shutter time of every output frame.
// Static scene: exact Embree segment intersection. Moving scene: conservative
// segment bounding box against each triangle's box, including all fur and fingers.
#define main movie_main
#include "../main.cpp"
#undef main
float first(V p,V d,float dist){
 RTCRayHit h{};h.ray=ray(p,d,dist);h.ray.tnear=0;h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&h);return h.ray.tfar;
}
int main(){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 float voices[1080];FILE*in=fopen("mouth","rb");if(!in||fread(voices,4,1080,in)!=1080)return 4;fclose(in);
 kitchen();liftBase();place(floorOrigin);baseDetail();lost();repair();commit();
 auto nm=home::bindings.size();auto fixed=std::move(sets[0]);auto glass=std::move(sets[1]);auto labels=std::move(sets[2]);
 V last;
 puts("frame,eye_x,eye_y,eye_z,aim_x,aim_y,aim_z,fov_scale,focus_m,iris_m,static_radial_m,static_crossing,moving_box_clearance_m,nut_x,nut_y,nut_z,jaw_closure,light");
 for(int i=0;i<1080;i++){
  home::bindings.resize(nm);F=Frame{};place(floorOrigin);t=i/24.f;speech=voices[i];seed=3419;
  camera();perform();
  float radial=.33;
  for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++)
   if(x||y||z)radial=min(radial,first(eye,V(x,y,z).unit(),.33));
  if(!i)last=eye;
  V leg=eye-last;float len=leg.len();
  int crossed=len>.000001f && first(last,leg.unit(),len)<len;
  V mid=(eye+last)*.5;
  float clear=.34;
  for(auto &s:sets){
   for(auto &q:s.tri){
    auto gap=[](float x,float a,float b,float c){
     return max(min(a,min(b,c))-x,x-max(a,max(b,c)));
    };
    float x=gap(mid.x,q.a.x,q.b.x,q.c.x);if(x>=clear)continue;
    float z=gap(mid.z,q.a.z,q.b.z,q.c.z);if(z>=clear)continue;
    float y=gap(mid.y,q.a.y,q.b.y,q.c.y);
    clear=min(clear,max(x,max(y,z)));
   }
   s.tri.clear();s.mat.clear();
  }
  V p=nutPos();
  printf("%d,%.7f,%.7f,%.7f,%.7f,%.7f,%.7f,%.7f,%.7f,%.7f,%.6f,%d,%.6f,%.6f,%.6f,%.6f,%.4f,%.4f\n",i,eye.x,eye.y,eye.z,target.x,target.y,target.z,fov,focusDist,iris,radial,crossed,clear-.5*len,p.x,p.y,p.z,grip(),ledGain);
  last=eye;
 }
 rtcReleaseScene(world);
}
