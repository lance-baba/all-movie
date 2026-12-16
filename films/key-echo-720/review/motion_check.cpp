#define main renderMovie
#include "../main.cpp"
#undef main
int main(){
 scene=3;home::begin();seat({-.27,0,-1.348},1.326,seafoam,false);
 int count=sets[0].tri.size();
 float top=-10;
 for(auto f:sets[0].tri)for(V p:{f.a,f.b,f.c})
 if(p.x>-1.4&&p.x<-.96&&p.z>-1.3&&p.z<-.89&&p.y<.51)top=max(top,p.y);
 room(false);isolateCushion();count=sets[0].tri.size();float low=10,slip=0,drift=0;int both=0;
 for(int i=0;i<60;i++){
  t=i/24.f;F=Frame{};sets[0].tri.resize(count);sets[0].mat.resize(count);sofa();
  for(int j=count;j<sets[0].tri.size();j++){
   Face f=sets[0].tri[j];for(V p:{f.a,f.b,f.c})low=min(low,p.y);
  }
 }
 for(int i=126;i<182;i++){
  t=i/24.f;
  if(min(liftFoot(1),liftFoot(-1))>1e-6)both++;
  for(int s:{-1,1}){
   V a(s*.101,.91,0),b(foot(s)-walk(),.054+lower()+liftFoot(s),0);
   V knee=bend(a,b,Z,.438,.427);
   drift=max(drift,max(abs((a-knee).len()-.438f),abs((b-knee).len()-.427f)));
   float now=foot(s),h=liftFoot(s);
   t=(i-1)/24.f;
   if(h<1e-6&&liftFoot(s)<1e-6)slip=max(slip,abs(now-foot(s)));
   t=i/24.f;
  }
 }
 printf("min hand y %.6f  upper bound seat region %.6f  both off ground %d  foot slide %.6f leg segment change %.6f\n",low,top,both,slip,drift);
 return low<top||both||slip>1e-5||drift>1e-5;
}
