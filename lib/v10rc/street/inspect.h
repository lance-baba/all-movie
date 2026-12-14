// Calibrated to the parked taxi and shop frontage of triad/rain. Metres.
// Cast against the committed production geometry, not the requested dimensions.
void inspectStreet(){
 commit();
 V origin(.81,0,-.39),right=disk(-.22),back=right.cross(Y);
 auto at=[&](float x,float y,float z){return origin+right*x+Y*y+back*z;};
 auto width=[&](int s,float y,float z){
  Hit h;
  if(!h.find(at(1.3*s,y,z),right*(-s),1.1))exit(41);
  return 1.3f-h.t;
 };
 float poke=-1,ground=0;
 for(float z:{-.912f,-3.691f})for(int s:{1,-1}){
  float tire=width(s,.334,z);
  float fender=width(s,.72,z);
  poke=max(poke,tire-fender);
  float lowest=1;
  for(size_t i=0;i<sets[0].tri.size();++i){
   if(sets[0].mat[i].k!=ASH)continue;
   auto t=sets[0].tri[i];
   for(V p:{t.a,t.b,t.c}){
    V r=p-origin;
    if(abs(r.dot(back)-z)<.04f&&abs(r.dot(right)*s-.9f)<.21f)lowest=min(lowest,r.y);
   }
  }
  if(lowest>.1)exit(42);
  ground=max(ground,abs(lowest));
 }
 auto roof=[&](float x){
  Hit h;
  if(!h.find(at(x,1.8,-1.74),-Y,.6))exit(43);
  return 1.8f-h.t;
 };
 float crown=roof(0)-(roof(-.62)+roof(.62))*.5;
 // Count both large faces of each fascia, ignoring thickness and setback.
 vector<float> heights;
 auto &m=sets[0];
 for(int i=0;i<m.tri.size();++i){
  auto f=m.tri[i];
  if(m.mat[i].k!=LIGHT||abs(f.a.x)<4.2||abs(f.a.x)>4.95||abs(f.b.x-f.a.x)>.001||
     abs(f.c.x-f.a.x)>.001||f.a.y<2.4||f.a.y>4.1)continue;
  float h=max({f.a.y,f.b.y,f.c.y})-min({f.a.y,f.b.y,f.c.y});
  if(max({f.a.z,f.b.z,f.c.z})-min({f.a.z,f.b.z,f.c.z})>2.5f&&h>.35&&h<1.27)heights.push_back(h);
 }
 int repeat=0;
 for(float v:heights)repeat=max(repeat,(int)count_if(heights.begin(),heights.end(),[v](float h){return fabsf(v-h)<.025;}));
 printf("{\"poke_mm\":%.2f,\"ground_mm\":%.2f,\"crown_mm\":%.2f,\"signs\":%zu,\"same_height\":%d}\n",
  poke*1000,ground*1000,crown*1000,heights.size()/4,repeat/4);
}
