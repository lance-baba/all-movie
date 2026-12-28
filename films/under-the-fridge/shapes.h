#pragma once
#include <array>
constexpr int WOOL=28, SATIN=29, SKIN=30, FIBRE=31;
const M suit(0x373e51,WOOL),lapel(0x2a303c,SATIN),skin(0xbd8870,SKIN),pelt(0xddd9ce,FIBRE);
float gauss(float x){return expf(-x*x);}
V turn(float a){return {sinf(a),0,cosf(a)};}
Frame pose(V p,float yaw,float pitch,float roll=0){
 V u=Y.cross(turn(yaw)),v=Y*cosf(pitch)+turn(yaw)*sinf(pitch);
 return place(p,u*cosf(roll)+v*sinf(roll),v*cosf(roll)-u*sinf(roll),u.cross(v));
}
template<class T> T cubic(T a,T b,T c,T d,float t){
 return b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*t)*t)*(.5*t);
}
template<class T> T spline(const vector<T>&p,float t){
 float q=sat(t)*(p.size()-1);
 int i=min(int(p.size())-2,(int)q);
 return cubic(p[max(i-1,0)],p[i],p[i+1],p[min(i+2,int(p.size())-1)],q-i);
}
template<class P> void grid(P point,M m,int nu=48,int nv=24){
 vector<V> last(nu+1);
 for(int j=0;j<=nv;j++){
  V prev,here;
  for(int i=0;i<=nu;i++){
   V v=point(float(i)/nu,float(j)/nv);
   if(i&&j)quad(prev,last[i],v,here,m);
   prev=last[i];last[i]=here=v;
  }
 }
}
void stroke3(V a,V b,V c,float r,M m,float end=0,int steps=12){
 V last=a;
 for(int i=1;i<=steps;i++){
  float f=float(i)/steps;
  V q=mix(mix(a,b,f),mix(b,c,f),f);
  pipe(last,q,mix(r,end,f-1.f/steps),m,6,mix(r,end,f),false);last=q;
 }
}
// A tapered, continuously turning cross section. Reuse a transported tangent
// through the wrist, elbow, tail and fingers to avoid visible segment seams.
void form(vector<V> axis,vector<float> widths,M m,V guide=X,float ratio=1,int n=22,int bends=28,float wrinkle=0){
 vector<V> last(n);V u=guide;
 for(int i=0;i<=bends;i++){
  float f=float(i)/bends;
  V p=spline(axis,f),d=(spline(axis,f+.001)-spline(axis,f-.001)).unit();
  V v=d.cross(u).unit();u=v.cross(d);
  float w=spline(widths,f);
  vector<V> next(n);
  for(int j=0;j<n;j++){
   float a=j*TAU/n;
   float ripple=wrinkle*(.26*sin(6*a+5*f)+.2*cos(8*a-11*f)+.54*gauss((f-.54)*5)*sin(f*74+sin(a)*5));
   next[j]=p+(u*cosf(a)+v*(ratio*sinf(a)))*(w+ripple);
  }
  for(int j=0;j<n;j++){
   int k=(j+1)%n;
   if(i)quad(last[j],last[k],next[k],next[j],m);
   if(i==0||i==bends)tri(next[j],next[k],p,m);
  }
  last.swap(next);
 }
}
