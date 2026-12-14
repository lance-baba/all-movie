// Raw full-precision floats. Keep only opaque triangles intersecting the swept
// rain footprint, plus a 25 cm margin. All shelter rays are vertical (+Y).
#include <cstring>
struct CameraSample {
 unsigned version,width,height,spp,triangles;
 V origin,centre,view,right,up;
 float scale,time;
};
static_assert(sizeof(V)==12 && sizeof(CameraSample)==88);
static void storeLayer(const char* path,int W,int H,int S,const vector<V>& rgb,
                       const vector<float>& depth,V f,V a,V b,float scale){
 V o=rig[0].centre;
 vector<Face> blockers;
 for(auto &t:sets[0].tri){
  auto p=t.a-o,q=t.b-o,r=t.c-o;
  if(max({p.x,q.x,r.x})< -17.25f||min({p.x,q.x,r.x})>10.25f+seconds*2.22f||
     max({p.z,q.z,r.z})< -16.25f||min({p.z,q.z,r.z})>5.25f+seconds*.36f)continue;
  blockers.push_back(t);
 }
 CameraSample m{1u,unsigned(W),unsigned(H),unsigned(S),unsigned(blockers.size()),
                eye,o,f,a,b,scale,seconds};
 auto file=fopen(path,"wb");
 if(!file||fwrite(&m,sizeof m,1,file)!=1||
    fwrite(rgb.data(),sizeof(V),rgb.size(),file)!=rgb.size()||
    fwrite(depth.data(),sizeof(float),depth.size(),file)!=depth.size()||
    fwrite(blockers.data(),sizeof(Face),blockers.size(),file)!=blockers.size()||
    fclose(file))exit(11);
}
static void loadLayer(const char* path,int W,int H,int S,vector<V>& rgb,
                      vector<float>& depth,V &f,V &a,V &b,float &scale){
 auto file=fopen(path,"rb");
 CameraSample m{};
 if(!file||fread(&m,sizeof m,1,file)!=1||m.version!=1||m.width!=W||
    m.height!=H||m.spp!=S||m.triangles>1000000)exit(12);
 eye=m.origin;rig[0].centre=m.centre;seconds=m.time;
 f=m.view;a=m.right;b=m.up;scale=m.scale;
 auto &blockers=sets[0].tri;
 blockers.resize(m.triangles);
 if(fread(rgb.data(),sizeof(V),rgb.size(),file)!=rgb.size()||
    fread(depth.data(),sizeof(float),depth.size(),file)!=depth.size()||
    fread(blockers.data(),sizeof(Face),blockers.size(),file)!=blockers.size()||
    fgetc(file)!=EOF||fclose(file))exit(13);
 commit();
}
