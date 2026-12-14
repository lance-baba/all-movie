// The sea shader estimates its own normal. Preserve the original two triangles
// and their winding for each cell. Evaluate only the shared vertex positions.
template<class T> void ocean(int nx,int ny,M m,T fn){
 static vector<V> points;
 int stride=nx+1;points.resize(stride*(ny+1));
 auto &s=sets[0];int offset=s.tri.size();
 s.tri.resize(offset+2*nx*ny);s.mat.resize(s.tri.size(),m);
 #pragma omp parallel for
 for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)
  points[j*stride+i]=fn(i/float(nx),j/float(ny));
 #pragma omp parallel for
 for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
  int p=j*stride+i,k=offset+2*(j*nx+i);
  s.tri[k]={points[p],points[p+1],points[p+stride+1]};
  s.tri[k+1]={points[p+stride+1],points[p+stride],points[p]};
 }
}
RTCDevice device;
void updateWorld(bool first){
 static size_t counts[3];
 if(first){
  device=rtcNewDevice("threads=4");world=rtcNewScene(device);
  rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);
  rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);
 }
 for(unsigned i=0;i<3;i++){
  auto &s=sets[i];size_t n=s.tri.size();
  if(!first&&counts[i]!=n)exit(11);
  counts[i]=n;
  if(!n)continue;
  if(first){
   auto g=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
   rtcSetGeometryBuildQuality(g,RTC_BUILD_QUALITY_REFIT);
   rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,s.tri.data(),0,12,n*3);
   auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
   for(unsigned j=0;j<n*3;j++)idx[j]=j;
   rtcSetGeometryMask(g,i?2:1);rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,i);rtcReleaseGeometry(g);
  }else{
   auto g=rtcGetGeometry(world,i);
   rtcUpdateGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0);rtcCommitGeometry(g);
  }
 }
 rtcCommitScene(world);
 if(rtcGetDeviceError(device)!=RTC_ERROR_NONE)exit(12);
}
void bay();
void geometry(int frame){
 for(auto &s:sets){s.tri.clear();s.mat.clear();}
 smoothFaces.clear();rivetSeats.clear();lamps.clear();
 F=Frame();seed=4817;
 clockPose((frame/71.f)*71/24);
 shell();gantries();house();endHull=sets[0].tri.size();sway();bay();tracking();
 if(endHull!=173592 || sets[0].tri.size()!=702626 || rampStart>=rampEnd)exit(13);
}
