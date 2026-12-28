namespace street {
// World space vertex measurements in a rigid reference frame.
struct Samples {
 size_t start;
 Frame coords;
 Samples():start(sets[0].tri.size()),coords(F){}
 template<class Eval> void report(const char* key,int side,Eval distance) const{
  if(!getenv("FIT"))return;
  float low=1e3;size_t hits=0;
  for(size_t j=start;j<sets[0].tri.size();j++){
   auto tr=sets[0].tri[j];for(V x:{tr.a,tr.b,tr.c}){
    V v=x-coords.o;
    float d=distance(V(v.dot(coords.x),v.dot(coords.y),v.dot(coords.z)));
    if(d==999)continue;
    if(d<low)low=d;
    if(abs(d)<.001)hits++;
   }
  }
  printf("%d %s %d %.5f %zu\n",loc,key,side,low*1000,hits);
 }
};
}
