#include <unordered_map>
struct Key{
 int a,b,c;
 Key(V p):a(lroundf(20000*p.x)),b(lroundf(20000*p.y)),c(lroundf(20000*p.z)){}
 bool operator==(const Key&o)const{return a==o.a&&b==o.b&&c==o.c;}
};
struct Hash{size_t operator()(Key q)const{return (q.a*73856093u)^(q.b*19349663u)^(q.c*83492791u);}};
vector<Face> sn;
void averageNormals(){
 unordered_map<Key,V,Hash> sums;
 auto &triangles=sets[0].tri;
 sn.resize(triangles.size());sums.reserve(sn.size());
 for(auto f:triangles){
  V n=(f.b-f.a).cross(f.c-f.a).unit();
  for(V v:{f.a,f.b,f.c}){auto &t=sums[v];t=t+n;}
 }
 for(int j=0;j<triangles.size();j++){
  auto f=triangles[j];
  V n=(f.b-f.a).cross(f.c-f.a).unit();
  auto s=[&](V v){V a=sums[v].unit();return a.dot(n)<.31f?n:(a*.958f+n*.042f).unit();};
  sn[j]={s(f.a),s(f.b),s(f.c)};
 }
}
V normalAt(int k,float u,float v,V dir,V fallback){
 auto f=sn[k];
 V n=(f.a*(1-u-v)+f.b*u+f.c*v).unit();
 if(n.dot(fallback)<0)n=-n;
 return n.dot(dir)<0?n:fallback;
}
