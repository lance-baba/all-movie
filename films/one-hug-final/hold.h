// The cat rises into the crook of both arms. Its cheek compresses against the
// lapel, slides a few cm, then separates. The strands stay in jacket space.
void cuddle(){
 const bool firstHug=clockTime<.5;
 const float lift=firstHug?1:cue(19.60,20.13), nest=firstHug?cue(-1,-.58):cue(19.91,20.42);
 const float release=firstHug?cue(-.59,.32):cue(20.79,21.40);
 const float h=firstHug?-.093+.018*nest-.34*release:-.23*(1-lift)+.027*nest-.176*release+.002*sin(clockTime*9);
 const float z=firstHug?.003+.043*release:.056*(1-lift)-.008*nest+.055*release;
 const V offset(-.022*(1-lift)+.027*release,h,z);
 // Support the chest and hindquarters separately.
 for(int s:{-1,1}){
  bool left=s==-1;
  V wrist=(left?V(-.151,1.193,.303):V(.138,1.166,.302))+offset;
  V shoulder(.201*s,1.395,.003);
  V guide=V(.39*s,-1,-.29);
  V v=(wrist-shoulder).unit();
  V elbow=mix(shoulder,wrist,.566)+(guide-v*guide.dot(v)).unit()*sqrtf(max(.0003f,.31f*.31f-powf((wrist-shoulder).len()*.566,2)));
  sleeve(shoulder,elbow,wrist);
  supportedHand(wrist,wrist+V(-.051*s,left?.002:.021,.028),V(-.978*s,.208,0),V(.208*s,.978,0));
 }
 auto before=place(offset);
 seed=305;auto &mesh=sets[0];static size_t headSize=0;
 if(!headSize){
  size_t first=mesh.tri.size();catFace();headSize=mesh.tri.size()-first;
  mesh.tri.resize(first);mesh.mat.resize(first);seed=305;
 }
 size_t start=mesh.tri.size();cat();
 mesh.tri.resize(mesh.tri.size()-headSize);mesh.mat.resize(mesh.tri.size());
 for(size_t k=start;k<mesh.tri.size();k++){
  auto &q=mesh.tri[k];
  for(auto p:{&q.a,&q.b,&q.c}){
   V d=*p-F.o;float tail=sat((1.125-d.y)*6.9);
   if(d.x>.048){
    p->x+=tail*(.042*sin(6*clockTime)+.015);
    p->z+=tail*.03*cos(clockTime*5);
   }
   // Let the neck follow the moving head without stretching the paws.
   float neck=sat((d.y-1.30)*15)*sat((.308-d.z)*29);
   p->z-=.018*nest*neck;
  }
 }
 float nuzzle=cue(20.01,20.46)-cue(20.78,21.19);
 if(firstHug)nuzzle=nest*(1-release);
 V cheek(-.122+.027*nest-.054*release,1.397-.022*nest+.004*sin(8*clockTime),.262-.022*nuzzle+.017*release);
 pose(cheek,firstHug?.22+.65*nuzzle-.34*release:.81+.42*nuzzle-.85*release,firstHug?-.11+.24*release:-.71+.58*nuzzle+.4*release,.08+.32*nuzzle-.21*release);
 seed=304;catFace();F=before;
 if(firstHug)return;
 seed=1802;
 for(int j=0;j<140;j++){
  float u=R(-1,1),v=R(-1,1);
  if(u*u+v*v>1||R()>1.10f-.57*(u*u+v*v))continue;
  float x=-.104+.056*u+.009*v,y=1.394+.041*v+.008*u;
  float a=R(-1.31,1.4),len=R(.005,.022),arch=R(-.005,.005);
  if(clockTime<20.21+.16*(u+1))continue;
  auto strand=[&](float f){
   float xx=x+len*(f-.5)*cosf(a),yy=y+len*(f-.5)*sinf(a)+arch*sinf(PI*f);
   float lap=smooth(sat((xx+.159-(1.405-yy)*.62)/.016));
   return facePoint(xx,yy,.004+.015*lap+.0013*sin(PI*f));
  };
  for(int k=0;k<5;k++)pipe(strand(.2*k),strand(.2*(k+1)),.00048,M(0xf6efdb,LIGHT).scale(.76+.11*(j%3)),6,.00032,false);
 }
}
