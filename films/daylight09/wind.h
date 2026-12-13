float rayTime,waveTime;
V viewOrigin,viewAxis;
thread_local float surface;
thread_local int kind;
constexpr int steps=16;
vector<Face> poses[steps];
V bend(V p,float t){
 float phase=1.7f*t-.6f*p.x+.31f*p.z;
 float gust=sinf(phase)+.31f*sinf(3.8f*t-p.z+.92f*p.x+p.y*.8f);
 float mass=scene==1?sat((6.3f-p.y)*.23f)*sat((p.x+8.1f)*.6f):sat((p.y-2.1f)*.18f);
 V delta(.175f*gust,.029f*sinf(phase*1.3f),.085f*cosf(phase+.42f*t));
 return p+delta*mass;
}
void animate(RTCGeometry g,const vector<Face>&src){
 rtcSetGeometryTimeStepCount(g,steps);
 size_t n=src.size();
 for(int k=0;k<steps;k++){
  auto &t=poses[k];t.resize(n);
  float seconds=k*(5.f/(steps-1));
  #pragma omp parallel for
  for(size_t i=0;i<n;i++){
   auto &a=src[i];
   t[i]={bend(a.a,seconds),bend(a.b,seconds),bend(a.c,seconds)};
  }
  rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,k,RTC_FORMAT_FLOAT3,t.data(),0,12,3*n);
 }
}
