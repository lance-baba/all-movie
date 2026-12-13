#include <embree4/rtcore.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <cstdint>
#include <omp.h>
using namespace std;
constexpr float PI=3.14159265f,TAU=PI*2;
struct V{
 float x,y,z;
 V(float a=0):x(a),y(a),z(a){}
 V(float x,float y,float z):x(x),y(y),z(z){}
 V operator-()const{return {-x,-y,-z};}
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return *this+-a;}
 V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 V operator/(float a)const{return *this*(1/a);}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
 float len()const{return sqrtf(dot(*this));}
 V unit()const{return *this/max(.00000001f,len());}
};
const V X(1,0,0),Y(0,1,0),Z(0,0,1);
V rgb(int h){V a=V(h>>16&255,h>>8&255,h&255)/255;return a*a;}
thread_local unsigned seed=1;
float R(float l=0,float h=1){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return l+(h-l)*(seed>>8)/16777216.f;}
V disk(float a){return V(cosf(a),0,sinf(a));}
V ball(){float c=R(-1,1);return disk(R(0,TAU))*sqrtf(1-c*c)+Y*c;}
V ortho(V v){return (abs(v.y)<.88f?Y:X).cross(v).unit();}
float sat(float x){return min(1.f,max(0.f,x));}
template<class T>T mix(T a,T b,float x){return a+(b-a)*x;}
float smooth(float x){return x*x*(3-2*x);}
float hash2(int x,int y){unsigned n=x*31271371u+y*237113u;n=(n^(n>>16))*0x7feb352du;n=(n^(n>>15))*0x846ca68bu;return (n^(n>>16))/4294967296.f;}
float N(float u,float v){
 int x=floorf(u),y=floorf(v);float a=smooth(u-x),b=smooth(v-y);
 return mix(mix(hash2(x,y),hash2(x+1,y),a),mix(hash2(x,y+1),hash2(x+1,y+1),a),b);
}
float fb(float u,float v,int oct=6){float f=0,a=.52;for(int i=0;i<oct;i++){f+=a*N(u,v);float t=u;u=u*1.66f+v*1.19f;v=v*1.66f-t*1.19f;a*=.49f;}return f;}
enum Kind{PLAIN,ROCK,CONCRETE,WOOD,BARK,METAL,LEAF,GLASS,MIRROR,WATER,ASPHALT,PAINT,LIGHT,BRICK,SHINGLE,FARGLASS,TYPE=60};
struct M{
 V c;int k;
 M(int h=0xffffff,int k=PLAIN):c(rgb(h)),k(k){}
 M(V c,int k=PLAIN):c(c),k(k){}
 M scale(float s)const{return {c*s,k};}
};
const M iron(0x30373b,METAL),chrome(0xaab3b5,METAL),brass(0xbf8a4f,METAL),stone(0xd8d4c8,CONCRETE),oak(0xb06c38,WOOD),cream(0xfff6dc),glass(0x80b9c7,GLASS);
struct Face{V a,b,c;};
struct Mesh{vector<Face> tri;vector<M> mat;};
Mesh sets[3];
struct Frame{
 V o,x=X,y=Y,z=Z;
 V vec(V a){return x*a.x+y*a.y+z*a.z;}
 V pt(V a){return o+vec(a);}
};
Frame F;
Frame place(V p,V u=X,V v=Y,V w=Z){Frame old=F;F={F.pt(p),F.vec(u),F.vec(v),F.vec(w)};return old;}
void tri(V a,V b,V c,M m){
 auto &s=sets[m.k>=TYPE?2:m.k==GLASS];s.tri.push_back({F.pt(a),F.pt(b),F.pt(c)});s.mat.push_back(m);
}
void quad(V a,V b,V c,V d,M m){tri(a,b,c,m);tri(c,d,a,m);}
void panel(V p,V a,V b,M m){a=a*.5;b=b*.5;quad(p-a-b,p+a-b,p+a+b,p-a+b,m);}
void box3(V p,V a,V b,V c,M m){
 for(int s:{-1,1}){panel(p+a*(.5*s),b,c,m);panel(p+b*(.5*s),c,a,m);panel(p+c*(.5*s),a,b,m);}
}
void box(V p,V size,M m){box3(p,X*size.x,Y*size.y,Z*size.z,m);}
void beam(V a,V b,float w,float h,M m){V t=(b-a).unit(),u=ortho(t);box3((a+b)*.5,b-a,u*w,t.cross(u)*h,m);}
void pipe(V a,V b,float r,M m,int n=8,float tip=-1,bool caps=true){
 V d=(b-a).unit(),u=ortho(d),v=d.cross(u),l=u;if(tip<0)tip=r;
 for(int i=1;i<=n;i++){float t=TAU*i/n;V q=u*cosf(t)+v*sinf(t);
 quad(a+l*r,a+q*r,b+q*tip,b+l*tip,m);
 if(caps){tri(a,a+l*r,a+q*r,m);tri(b,b+l*tip,b+q*tip,m);}l=q;}
}
void oval(V p,V s,M m,int n=12,float jag=0){
 V a[2][70];for(int j=0;j<=n/2;j++){
 float t=TAU*j/n-PI/2;
 for(int i=0;i<n;i++){float b=TAU*i/n;a[j%2][i]=p+(disk(b)*cosf(t)+Y*sinf(t))*s*R(1-jag,1+jag);}
 if(j)for(int i=0;i<n;i++){int h=(i+1)%n;quad(a[j%2][i],a[(j+1)%2][i],a[(j+1)%2][h],a[j%2][h],m);}}
}
void ring(V p,V u,V v,float r,float w,M m,int n=36){
 V a=p+u*r;for(int i=1;i<=n;i++){float t=i*TAU/n;V b=p+(u*cosf(t)+v*sinf(t))*r;pipe(a,b,w,m,6,w,false);a=b;}
}
void label(int id,V p,float w,float h,M ink=cream){panel(p,X*w,Y*h,{ink.c,TYPE+id});}
int scene,flags;
V eye,target,sun;
float fov,exposure=1,shift=0;
