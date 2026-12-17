// Fixed world, fixed sun. Never bake the moving actors or view-dependent terms.
#include <atomic>
struct Irradiance {V fill;float disk;};
vector<V> cliffPoints;
vector<Irradiance> rockLight;
unique_ptr<atomic<unsigned char>[]> occupied;
void beginLight(){
 size_t n=cliffNormals.size();
 if(n!=cliffPoints.size())abort();
 rockLight.resize(n);
 occupied.reset(new atomic<unsigned char>[n]());
}
struct alignas(64) CounterRock {unsigned long long n=0; char pad[56];};
CounterRock countsRock[64];
Irradiance solveRock(int id){
 int lane=omp_get_thread_num();if(lane>=64)abort();countsRock[lane].n++;
 V n=cliffNormals[id],p=cliffPoints[id]+n*.032f;
 V x=ortho(n),y=n.cross(x),a=ortho(sun),b=sun.cross(a);
 V energy;
 float direct=0;
 for(int i=0;i<16;i++){
  float f=(i+.5f)/16,angle=2.399963f*i;
  float u=cosf(angle)*sqrtf(f),v=sinf(angle)*sqrtf(f);
  V w=x*u+y*v+n*sqrtf(1-f);
  RTCRayHit h{};h.ray=ray(p,w,55,1);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&h);
  if(h.hit.geomID==RTC_INVALID_GEOMETRY_ID){
   energy=energy+ambient*(.46f+.79f*sat(w.y));
  }else{
   V m=V(h.hit.Ng_x,h.hit.Ng_y,h.hit.Ng_z).unit();
   if(m.dot(w)>0)m=-m;
   M mat=sets[h.hit.geomID].mat[h.hit.primID];
   V tint=mat.k==50?rgb(0x867e69):mat.c;
   V hit=p+w*h.ray.tfar+m*.015;
   float gain=sat(m.dot(sun));
   if(gain>0&&blocked(hit,sun,620))gain=0;
   energy=energy+tint*(ambient*.72+solar*(gain*.76))+ambient*(.26*ease(0,24,h.ray.tfar));
  }
  V direction=(sun+(a*u+b*v)*.017f).unit();
  if(n.dot(direction)>0&&!blocked(p,direction,620))direct+=1.f/16;
 }
 return {energy/16,direct};
}
Irradiance readRock(int id){
 auto &state=occupied[id];
 if(state.load(memory_order_acquire)!=2){
  unsigned char empty=0;
  if(state.compare_exchange_strong(empty,1)){
   rockLight[id]=solveRock(id);
   state.store(2,memory_order_release);
  }else while(state.load(memory_order_acquire)!=2){}
 }
 return rockLight[id];
}
void cliffLight(V index,float u,float v,V n,float &li,V &amb){
 auto a=readRock(int(index.x)),b=readRock(int(index.y)),c=readRock(int(index.z));
 V e=a.fill*(1-u-v)+b.fill*u+c.fill*v;
 float disk=a.disk*(1-u-v)+b.disk*u+c.disk*v;
 // Retain hard contact detail and the per-sample shading normal.
 li=.32f*li+.68f*disk*sat(.085f+.915f*n.dot(sun));
 amb=amb*.39f+e*.92f;
}
