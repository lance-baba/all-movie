// Extra geometry uses Embree's time interpolation. Each exposure has a single
// physical time, shared by visibility, ambient occlusion and reflection rays.
float motionTime=0,seconds=0;
int shotID=0;
vector<Face> poses[5];
vector<M> surfaceIDs;
RTCRay timedRay(V a,V b,float length,unsigned mask){
 auto r=ray(a,b,length,mask);r.time=motionTime;return r;
}
bool testShadow(V p,V d,float end){
 auto r=timedRay(p,d,end,1);rtcOccluded1(world,&r);return r.tfar<0;
}
void attach(){
 if(poses[0].empty())return;
 auto dev=rtcGetSceneDevice(world);
 auto g=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
 rtcSetGeometryTimeStepCount(g,5);size_t faces=poses[0].size();
 for(int i=0;i<5;i++)rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,i,RTC_FORMAT_FLOAT3,poses[i].data(),0,12,faces*3);
 auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,faces);
 for(int j=0;j<faces*3;j++)idx[j]=j;
 rtcSetGeometryMask(g,1);rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,3);rtcReleaseGeometry(g);
 rtcCommitScene(world);rtcReleaseDevice(dev);
 fprintf(stderr,"moving %zu faces\n",faces);
}
float vibration(float t){
 float a=TAU*(t*6.15f+.14f*t*t);
 return (.65f*sinf(a)+.35f*sinf(a*.561f))*remap(.14,.86,t)*(.62+.38*sq(cosf(6.2*t)));
}
void action(float t){
 seconds=t;motionTime=0;
 if(shotID==3)motionTime=.5f+.5f*vibration(t);
 if(shotID==6)motionTime=.5f*(remap(.176,.27,t)+remap(1.176,1.27,t));
}
V waterNormal(V p,V n){
 if(flags&1024)return n;
 V d=p-V(-.925f,.018f,2.76f);
 float r=d.len(),v=0;
 for(float start:{.21f,.494f,1.28f,1.534f,2.31f,2.531f}){
  float s=(seconds-start)*.85f-r;
  v+=.043f*remap(-.044,.057,s)*remap(.57f,.03f,s)*sinf(79*s)/(1+1.65f*r);
 }
 if(shotID==1)return (n+d.unit()*v+V(.0019*sinf(p.z*113+seconds*31),0,.0018*sinf(p.x*96+seconds*27))).unit();
 return (n+V(.0015f*sinf(p.z*43+seconds*5.3f),0,.0011f*cosf(p.x*15+seconds*3))).unit();
}
thread_local int primary=0;
thread_local V reflectedLight;
