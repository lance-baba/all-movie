// One process per take. Keep the two immobile parts of the opaque room.
// The cushion, actor meshes, glass and lettering get fresh geometry buffers.
#include <cstring>
namespace cached_room {
RTCDevice device{};
unsigned first, after, roomEnd;
bool attached[6]{};
unsigned offsets[6]{};

void section(unsigned id, unsigned layer, unsigned begin, unsigned end) {
 if (attached[id]) {
  rtcDetachGeometry(world,id);
  attached[id]=false;
 }
 if (begin==end) return;
 unsigned n=end-begin;
 offsets[id]=begin;
 auto g=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
 // The film resizes its mesh vectors each frame. Embree must own the copy.
 static_assert(sizeof(Face)==36);
 auto vertices=rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,12,n*3);
 std::memcpy(vertices,sets[layer].tri.data()+begin,sizeof(Face)*n);
 auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
 for(unsigned j=0;j<n*3;j++) idx[j]=j;
 rtcSetGeometryMask(g,layer?2:1);
 rtcCommitGeometry(g);
 rtcAttachGeometryByID(world,g,id);
 rtcReleaseGeometry(g);
 attached[id]=true;
}

void closeScene() {
 if(device) {
  rtcReleaseScene(world);
  rtcReleaseDevice(device);
 }
}
}

void commit() {
 using namespace cached_room;
 bool cold=!device;
 if(cold) {
  device=rtcNewDevice("threads=4");
  world=rtcNewScene(device);
  rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);
  rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);
  section(0,0,0,first);
 }
 section(3,0,first,after);
 if(cold) section(4,0,after,roomEnd);
 section(5,0,roomEnd,sets[0].tri.size());
 for(int i=1;i<=2;i++) section(i,i,0,sets[i].tri.size());
 rtcCommitScene(world);
 if(rtcGetDeviceError(device)!=RTC_ERROR_NONE) exit(11);
}
