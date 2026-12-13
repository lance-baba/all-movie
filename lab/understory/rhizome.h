// The root collar and ridges continue into tapering roots. Each root
// reads the underlying rock profile before a second contact raster pass.
void collar(){
 size_t mark=sets[0].tri.size();
 M bark(0x755543,cambium);
 quilt(276,154,bark,[](float u,float v){
  float a=u*TAU;
  float y=v*3.448f-.2f;
  V w=disk(a+.051f*sin(6*v+a));
  float b=a+.19f*noise(w*2+Y*y*1.07f);
  float lobe=.35f*sq(sinf(b*5))+sq(sat(cosf(b*8+.69f)));
  float r=.466f-.069f*y+.183f*expf(-3*y)+.145f*expf(-2*y)*lobe;
  r+=.068f*noise(w*5+Y*y*.62)+.034f*noise(w*26+Y*y*4)+.016f*sin(b*48);
  V axis=V(.035+.399f*remap(.85,2.53,y)-.215f*remap(2.53,3.18,y),y,.085-.33*remap(2.37,3.09,y));
  return foot+axis+w*r;
 },true);
 auto branch=[&](V p,V d,float reach,float girth,float phase,bool small){
  V side=d.cross(Y);
  vector<V> path;
  int N=small?27:71;
  for(int i=0;i<=N;i++){
   float f=i/float(N);
   V a=p+d*(reach*f)+side*((sinf(phase+f*8)-sinf(phase))*.078*f+.023*sinf(f*21));
   float h=ground(a);
   a.y=small?mix(p.y,h,remap(0,.27,f))+.018f*sinf(phase+f*11)-f*.04f:
    h+(.539f+.32f*girth)*expf(-6.8f*f)+.047f*sinf(phase+f*9)-.12f*remap(.61,.98,f);
   path.push_back(a);
  }
  for(int t=0;t<11;t++)for(int j=1;j<N;j++)path[j].y=path[j].y*.5f+.25f*(path[j-1].y+path[j+1].y);
  quilt(small?11:31,N,bark,[&](float u,float v){
   float a=u*TAU+.44f*sinf(v*10);
   V q=path[int(v*N+.5f)];
   V w=side*cosf(a)+Y*((small?1.022f:1.32f)*sinf(a));
   float r=girth*(.089f+.94f*sq(1-v)+.25f*sinf(v*PI));
   return q+w*(r*(.78f+.27f*noise(w*5+q*4)+.1f*cosf(6*a)));
  },true);
  return path;
 };
 for(int i=0;i<11;i++){
  V d=disk(.62f*i+R(-.186,.18));
  auto v=branch(foot+d*.286,d,R(1.143,2.403),R(.125,.282),R(0,7),false);
  for(int j=0;j<5;j++){
   V a=v[int(R(23,54))],w=(d+d.cross(Y)*R(.61,2.6)*(j%2?1:-1)).unit();
   branch(a,w,R(.42,1.16),R(.024,.071),R(0,TAU),true);
  }
 }
 imprint(mark);
}
void settle(){
 size_t mark=sets[0].tri.size();
 for(int i=0;i<6180;i++){
  V p(R(-4.39,4.56),0,R(-5.392,9.49));
  float y=ground(p);
  if(y>.25||(y>level+.07&&R()<.93))continue;
  float r=R(.008,.077)*(y<level?1.21f:.52f);
  if(y<level-.071&&R()<.47)continue;
  p.y=y+r*.115f;
  cobble(p,r,M(mix(rgb(0x372922),rgb(0x98836c),R()),pebble),p.z>6.1&&p.z<9&&p.x>-.9&&p.x<2.74?20:r>.036?9:6);
 }
 imprint(mark);shoreField();
}
