#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
int frame;
float focusDist,iris;
const V origin(0,.934,.09);
const M flesh(0xf9bc94,SKIN),nail(0xf5c3ae,SKIN),knit(0x125866,WOOL),band(0x164052,WOOL),peel(0xd32625,ENAMEL),fruit(0xffeab3),teal(0x138a89,ENAMEL);
#include "camera.cpp"
#include "resolve.cpp"
struct Track {V x,y,z,wrist,p[5][4],center,normal;};
void model(const Track &h){
 V x=h.x,y=h.y,z=h.z,w=h.wrist;
 form({w-z*580,w-z*290,w-z*54,w-z*28},{54,46,38,35},knit,x,.89,36,25,.025);
 form({w-z*52,w-z*43,w-z*28,w-z*9},{38,40,36,33},band,x,.84,36,22,.01);
 form({w-z*37,w-z*12,w+z*13,w+z*38,w+z*64,w+z*78,w+z*83,w+z*86+x*2},
      {29,27,30,36,41,39,30,14},flesh,x,.52,40,40);
 auto q=place(w+x*(-15)+y*10+z*35,x,y,z);
 oval(V(0),{20,16,33},flesh,22);F=q;
 const float radii[][4]={{15,12,10,9},{10,9,8,7.5},{10,9,8,7.5},{9,8,7.5,7},{8.5,7,6,6}};
 for(int i=0;i<5;i++){
  auto p=h.p[i];auto r=radii[i];
  V f=(p[3]-p[2]).unit(),side=i?x:y;
  V back=f.cross(side).unit()*(-1.f);
  if(!i){V outward=y-x*.45;back=(outward-f*f.dot(outward)).unit();}
  V g=side.unit();
  form({p[0],p[1],p[2],p[3]},{r[0],r[1],r[2],r[3]},flesh,g,1,22,22);
  for(int j=0;j<4;j++)oval(p[j],V(r[j]),flesh,15);
  V lateral=back.cross(f);
  auto old=place(p[3]+back*(r[3]*.91)-f*3,lateral,back,f);
  oval(V(0),V(r[3]*.68,1.3,r[3]*.86),nail,20);
  oval(V(0,.96,3.5),V(r[3]*.57,.43,1.42),M(0xffdfc6,SKIN),16);F=old;
 }
}
void demo(const Track &h){
 int shot=frame/96;
 V c=h.center,n=h.normal;
 if(!shot){
  auto old=place(V(-45,0,0),X,Y,Z);
  home::lathe({{0,0},{44,0},{45,4},{42,7},{24,12},{18,22},{21,48},{24,53},{24,54},{0,54}},kOak,60);
  ring(Y*15,X,Z,21,1.3,gilt);F=old;
  pipe(c-n*3.5f,c+n*3.5f,35,fruit,80);
  ring(c,n.cross(Y).unit(),Y,33,2.85,peel,74);
  ring(c+n*3.55f,n.cross(Y).unit(),Y,8,.74,M(0xd6aa5b),30);
  for(float a:{-.6f,1.5f,3.5f})oval(c+n*3.55f+Y*(5*cos(a))+n.cross(Y)*(5*sin(a)),{1.2,2.2,.57},M(0x9b592a),10);
 }else if(shot==1){
  auto old=place(c-Y*56,X,Y,Z);
  home::lathe({{0,0},{34,0},{38,4},{38,109},{37,112},{34,112},{34,10},{0,10}},teal,72);
  ring(Y*108,X,Z,37.7,1.1,gilt,68);
  ring(Y*11,X,Z,37.7,1,creamWall,68);
  F=old;
 }else{
  auto old=place(V(-45,0,0),X,Y,Z);
  home::lathe({{0,0},{30,0},{31,4},{24,8},{13,13},{12,29},{14,36.34},{12,36.34},{8,29},{0,27}},teal,64);
  ring(Y*30,X,Z,12.4,.82,gilt);F=old;
  oval(c,V(32),M(0xf4981f,ENAMEL),40,.004);
  oval(c+Y*31.8,{3,1,3},sage,14);
 }
 model(h);
}
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 auto read=[](const char* file,void*d,size_t n){FILE* f=fopen(file,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read("volume.bin",probes,sizeof probes);
 Track track[288];read("track.bin",track,sizeof track);
 kitchen();place(origin);
 box(-Y*.029,{1.667,.058,.699},M(0xbc8757,OAK));
 for(int i=-4;i<=4;i++)box({0,.0001,.081*i},{1.65,.00017,.00041},M(0x8a5534));
 auto q=place({-.26,0,-.15});
 home::lathe({{0,.002},{.078,0},{.119,.019},{.119,.024},{.071,.01},{0,.01}},milk,64);
 ring(Y*.023,X,Z,.118,.0013,gilt,68);
 for(int k=0;k<3;k++){
  V c(.046*(k-1),.048,k==1?-.046:.018);
  oval(c,V(.037,.035,.037),k?peel:sage,38);
  pipe(c+Y*.032,c+Y*.047+X*.004,.0016,walnut);
  oval(c+Y*.04+X*.012,{.014,.002,.006},M(0x5e8322),16);
 }
 F=q;F=Frame{};
 auto nm=home::bindings.size();
 commit();for(int k=0;k<3;k++)swap(permanent[k],sets[k]);
 int w=getenv("WIDTH")?atoi(getenv("WIDTH")):640;
 for(int j=1;j<argc;j++){
  frame=atoi(argv[j]);if(frame<0||frame>=288)return 2;
  seed=93213;
  for(int k=0;k<3;k++){sets[k].tri.clear();sets[k].mat.clear();}
  home::bindings.resize(nm);F=Frame{};camera();
  place(origin,X*.001,Y*.001,Z*.001);demo(track[frame]);F=Frame{};
  commit();resolve(frame,w);
 }
 rtcReleaseScene(world);
}
