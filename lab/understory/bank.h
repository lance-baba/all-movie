// Rest each blade on the local water/ground support. Dry leaves curl,
// waterlogged leaves lie lower and pick up iron-brown staining.
float bed(V p){return max(level,ground(p));}
void castLeaf(V p,float scale,bool floated){
 float r=scale*R(.035,.113);
 V u=disk(R(-PI,PI)),v=u.cross(Y);
 float y=bed(p);
 if(y>1.16||(floated&&y>level+.018))return;
 float curl=y>level+.001?R(.031,.195):R(.012,.111);
 V base=p; base.y=y+.0013f;
 float w=R(.32,.67);
 bool maple=R()<.56;
 float age=R();
 if(!maple)w*=.74f;
 M mat(mix(rgb(0x80260a),rgb(0xea9718),age),fallen);
 if(R()<.41)mat=M(mix(rgb(0x412414),rgb(0xb35414),age),fallen);
 auto pt=[&](float x,float z){
  V a=base+u*(r*(x-.41f))+v*(r*z);
  float h=bed(a);
  a.y=max(h+.0011f,base.y+clamp(h-y,-r*.24f,r*.24f))+r*curl*(sq(x-.39f)+sq(z)*1.41f)+r*(.021f*fabsf(z)*sinf(13*x+age*14)+.018f*z);
  return a;
 };
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(abs(bed(base+u*(.58f*r*i)+v*(r*w*j))-y)>.245f*r)return;
 if(abs(bed(pt(.93,0))-y)+abs(bed(pt(.09,0))-y)>.37*r)return;
 V c=pt(.33,0);
 c.y+=.00051f;
 for(int sign:{-1,1}){
  V last=pt(.02,0);
  for(int i=0;i<=18;i++){
   float t=i/18.f;
   float a=2.4f*(1-t),vein=maple?.529f+.457f*powf(.5f+.5f*cosf(a*7.32),2.53):1.f;
   float h=vein*R(.786,1.036);
   if(i==18)h=1;
   V q=maple?pt(.32f+.68f*h*cosf(a),sign*w*sinf(a)*h):pt(t,w*.657f*sign*powf(max(0.f,sinf(t*PI)),.84f)*(.95+.09f*cosf(i*2.447f))*(1.07f-.29f*t));
   tri(last,q,c,mat.scale(R(.67,1.09)));
   if(i%4==0&&i>1&&i<17){
    V r0=(maple?c:pt(t*.59f,0))+Y*.00042f;
    tri(r0-u*.00046f,r0+u*.00046f,q+Y*.00019f,mat.scale(1.57));
   }
   last=q;
  }
 }
 pipe(pt(-.21,0),pt(.851,.012)+Y*.00054f,.00075,M(0x8c5221,fallen),4,.00041,false);
}
void jetsam(){
 for(int j=0;j<94;j++){
  V p(R(-3.58,3.61),0,R(-5.27,10.3));
  for(int k=0,n=R(4,26);k<n;k++){
   V a=p+X*R(-.35,.35)+Z*R(-.18,.176);
   if(margin(a)>.073&&R()<.72)continue;
   castLeaf(a,R(.5,1.01),false);
  }
 }
 for(int k=0;k<860;k++){
  V p(R(-3.61,3.21),0,R(-8.4,-5.445));
  if(ground(p+Z*.058)<ground(p)-.04||ground(p-Z*.075)>ground(p)+.067||R()<.17)castLeaf(p,R(.37,1.04),false);
 }
 for(int j=0;j<546;j++){
  V p=foot+disk(R(0,TAU))*R(.69,2.28);
  if(ground(p)<.29)castLeaf(p,R(.42,.97),false);
 }
 for(int i=0;i<26;i++){
  float f=R(0,1);
  castLeaf({.788f+f*.991f,0,7.29f+.14f*sinf(f*6.3)+R(-.111,.143)},R(.416,.92),true);
 }
 for(int i=0;i<180;i++)castLeaf({R(-.62,2.31),0,R(-7.29,-5.49)},R(.414,.938),false);
 for(int j=0;j<33;j++){
  V a(R(-1.93,1.36),0,R(-4.71,9.95));
  for(int i=0,n=R(2,11);i<n;i++)castLeaf(a+disk(i*2.4)*R(.01,.264),.74,true);
 }
}
// Small cushion colonies are selected by actual recesses in the built mesh.
void verge(){
 for(int i=0;i<27500;i++){
  V p;
  if(i%3==0)p=foot+disk(R(0,TAU))*R(.44,2.35);
  else if(i%3==1)p={R(-3.8,4.6),0,R(-8.38,-5.42)};
  else p={R(-3.46,3.24),0,R(-5.4,9.4)};
  float h=ground(p);
  if(h<.019||h>1.04)continue;
  float step=max(ground(p-Z*.047),ground(p+X*.053))-h;
  if(step<.014&&fbm(p*3,3)<.604)continue;
  p.y=h;
  if(h>.39&&p.z>-5.29)continue;
  float len=R(.006,.016);
  M color(mix(rgb(0x48612a),rgb(0x94a442),R()),LEAF);
  for(int k=0;k<14;k++){
   V a=p+disk(k*2.4f)*R(0,len*1.52);
   float height=ground(a);
   if(abs(height-h)>.023f)continue;
   a.y=height-.003f;
   V t=disk(R(0,TAU))*.0011;
   tri(a-t,a+t,a+(Y+ball()*.41f)*len*R(.49,1.17),color.scale(R(.322,1.19)));
  }
  if(R()<.027f&&step>.026f)rosette(p-Y*.007,R(.021,.074));
 }
}
