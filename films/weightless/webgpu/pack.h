// Called from the original 12 Hz camera loop after terrainBake and rtcCommitScene.
#include <map>
#include <tuple>
#include <cstring>
using Key=tuple<float,float,float,int>;
static FILE *streamOut;
template<class T> void send(const vector<T> &v){
 if(!v.empty())assert(fwrite(v.data(),sizeof(T),v.size(),streamOut)==v.size());
}
unsigned enc(float a,unsigned top){return (unsigned)(sat(a)*top+.5f);}
unsigned radiance(V c){
 auto cv=[](float x){return enc(sqrtf(max(x,0.f)*.25f),1023);};
 return cv(c.x)|(cv(c.y)<<10)|(cv(c.z)<<20);
}
struct Compact {short x,y,z; unsigned short rgb;};
Compact compact(V pos,V c){
 assert(max({abs(pos.x),abs(pos.y),abs(pos.z)})<1.f);
 auto cv=[](float val,int top){return enc(sqrtf(max(val,0.f)/5),top);};
 auto word=cv(c.x,31)|(cv(c.y,63)<<5)|(cv(c.z,31)<<11);
 return {short(roundf(pos.x*32767)),short(roundf(pos.y*32767)),short(roundf(pos.z*32767)),(unsigned short)word};
}
struct ObjectMesh {
 vector<unsigned> idx;
 vector<V> xyz,albedo;
 vector<int> kind;
 void weld(Mesh &m,int start,int end,bool actor){
  map<Key,unsigned> ids;
  for(int t=start;t<end;t++){
   auto face=m.tri[t];auto mat=m.mat[t];
   for(auto v:{face.a,face.b,face.c}){
    Key key(v.x,v.y,v.z,actor?int(radiance(mat.c)):mat.k);
    auto p=ids.emplace(key,xyz.size());
    if(p.second){xyz.push_back(v);albedo.push_back(mat.c);kind.push_back(mat.k);}
    idx.push_back(p.first->second);
   }
  }
 }
 vector<Compact> light(Mesh& m,int start,V anchor,bool actor){
  vector<V> ns(xyz.size());
  for(int t=0;t<int(idx.size()/3);t++){
   auto face=m.tri[t+start];V n=(face.b-face.a).cross(face.c-face.a).unit();
   if(actor&&n.dot(eye-face.a)<0)n=-n;
   int q=3*t;
   for(auto p:{face.a,face.b,face.c}){
    int id=idx[q++];xyz[id]=p;ns[id]=ns[id]+n;
   }
  }
  if(actor)for(int t=0;t<int(idx.size()/3);t++){
    auto face=m.tri[t+start];int q=3*t;
    for(auto p:{face.a,face.b,face.c})assert((p-xyz[idx[q++]]).len()<.0009f);
  }
  vector<Compact> out(xyz.size());
  #pragma omp parallel for schedule(static)
  for(unsigned k=0;k<xyz.size();k++){
   V n=ns[k].unit(),p=xyz[k],d=(p-eye).unit(),c=albedo[k];
   if(actor){
    float lit=sat(n.dot(sun));
    if(lit>0&&blocked(p+n*.002+sun*.002,sun,2000))lit=0;
    V ambient=mix(V(.32,.285,.254),V(.34,.515,.724),sat(n.y*.65f+.47f))*V(.162,.218,.283);
    ambient=ambient+indirect(p+n*(stepSize*.73f))*1.58;
    V val=c*(ambient+V(6.3,4.01,2.07)*lit+V(.092))+V(.07,.062,.046)*sq(1-sat(-n.dot(d)));
    out[k]=compact((p-anchor)/2.5f,val);
   }else{
    Hit hit{};hit.normal=n;hit.mat=M(c,kind[k]);
    out[k]=compact(p*V(1.f/1500,1.f/512,1.f/2600),leaves(hit,p,d));
   }
  }
  return out;
 }
} actorMesh,groveMesh;
void exportFrame(int i,Flight q,const char* file){
 if(!i){
  streamOut=fopen(file,"wb");assert(streamOut);
  actorMesh.weld(sets[0],0,personEnd,true);
  if(zone==4)groveMesh.weld(sets[1],woodStart,sets[1].tri.size()-2,false);
  // Check the actual triangle positions, including the crowns, before packing.
  FILE* mesh=fopen("mesh.bin","rb");assert(mesh&&fseek(mesh,personEnd*120L,SEEK_SET)==0);
  float err=0;
  for(int j=gridStart;j<sets[1].tri.size()-(zone==4?2:0);j++){
   auto tri=sets[1].tri[j];
   for(auto v:{tri.a,tri.b,tri.c}){float a[10];assert(fread(a,40,1,mesh)==1);err=max(err,(v-V(a[0],a[1],a[2])).len());}
  }
  assert(fgetc(mesh)==EOF && err<1.e-5f);fclose(mesh);
  fprintf(stderr,"terrain maximum drift %.9f, actor vertices %zu, grove %zu\n",err,actorMesh.xyz.size(),groveMesh.xyz.size());
  send<unsigned>({0x76313031u,(unsigned)zone,(unsigned)gridW,(unsigned)gridH,(unsigned)actorMesh.idx.size(),(unsigned)actorMesh.xyz.size(),(unsigned)groveMesh.idx.size(),(unsigned)groveMesh.xyz.size()});
  vector<float> xz;
  for(int x=0;x<=gridW;x++)xz.push_back(points[x].x);
  for(int z=0;z<=gridH;z++)xz.push_back(points[z*(gridW+1)].z);
  send(xz);
  vector<float> heights;for(V p:points)heights.push_back(p.y);send(heights);
  vector<unsigned> colors(points.size());
  #pragma omp parallel for schedule(dynamic,128)
  for(int j=0;j<points.size();j++){
   V p=points[j],c=developed[j];
   if(zone==3 && lum(incident[j])>.0001f){
    V a=sun.cross(Y).unit(),b=a.cross(sun);
    int lit=0;
    for(int i=0;i<12;i++){
     float r=.00465f*sqrtf((i+.5f)/12),u=i*2.39996f;
     V d=(sun+(a*cosf(u)+b*sinf(u))*r).unit();
     lit+=!blocked(p+Y*.016f,d,4000);
    }
    c=c+incident[j]*(lit/12.f);
   }
   if(zone==4&&blocked(V(p.x,.046,p.z),sun,3200))colors[j]=1u<<30;
   colors[j]|=radiance(c);
  }
  send(colors);
  // Directional illumination of the cloud deck. No projection of terrain or actor.
  vector<unsigned> dome(480*144);V original=eye;eye=V(0,alt[zone],0);
  #pragma omp parallel for schedule(dynamic,32)
  for(int j=0;j<dome.size();j++){
   V d=V(((j%480+.5f)/480-.5f)*1.6f,((j/480+.5f)/144)*.48f,-1).unit();
   dome[j]=radiance(skyLayer(atmosphere(d),d,15000,j));
  }
  eye=original;send(dome);
  send(groveMesh.idx);
  if(zone==4)send(groveMesh.light(sets[1],woodStart,V(),false));
  send(actorMesh.idx);
 }
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f),side=a;
 a=a*cosf(rollAngle)+b*sinf(rollAngle);b=b*cosf(rollAngle)-side*sinf(rollAngle);
 auto four=[](V x,float t){send<float>({x.x,x.y,x.z,t});};
 four(eye,tanf(fov*PI/360));four(f,at);four(a,zone);four(b,gridW);
 four(q.actor.hip,gridH);four(sun,zone==2?.578:zone==3?.666:.687);
 send(actorMesh.light(sets[0],0,q.actor.hip,true));
 if(i==59)fclose(streamOut);
}
