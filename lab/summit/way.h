// Standard gauge, the platform datum and the drainage profile are in metres.
float axisX(float z){float u=max(0.f,-z-13);return 1.891f+.00462f*u*u;}
float embank(float x,float z){
 float r=abs(x-axisX(z));
 return -.82f-.425f*remap(1.56,2.564,r)+.038f*fb(x*1.96,z*1.96,3);
}
float floorY(float x,float z){
 float drop=fb(x*1.09f,z*.724f,5);
 float groove=remap(.029f,.005f,abs(remainderf(z+.4f,2.8f)));
 return .0174f+.052f*(drop-.51f)+.025f*(fb(x*4,z*4,4)-.47f)-.0061f*groove
  +.026f*remap(-2.21,-3.91,x)+.026f*remap(-.77,-.37,x)+.011f*remap(10,17,abs(z));
}
void gravel(V p,float r){
 int n=5;
 V a[5],b[5];
 float start=R(0,TAU),t=R(.472,1.02),h=R(.52,1.23);
 V top=p+Y*h*r+disk(start)*r*.38f;
 M m=M(mix(rgb(0x363134),rgb(0x8d7868),R()),GRIT).scale(R(.51,1.166));
 if(R()<.38)m=M(mix(rgb(0x383c41),rgb(0x959392),R()),GRIT);
 for(int k=0;k<n;k++){
  V u=disk(start+k*TAU/n+R(-.36,.36))*r*R(.82,1.211)*V(1.02,1,t);
  a[k]=p+u-Y*(r*.38);
  b[k]=p+u*R(.68,1.06)+Y*(r*h*R(.401,.878));
 }
 for(int k=0;k<n;k++){int j=(k+1)%n;quad(a[k],b[k],b[j],a[j],m);tri(b[k],b[j],top,m);}
}
void sleepers(){
 for(int i=-105;i<35;i++){
  float z=.641f*i,xx=axisX(z);
  V along=V(axisX(z+.5f)-axisX(z-.5f),0,1).unit();
  Frame old=place({xx,0,z},Y.cross(along),Y,along);
  M tie=M(mix(rgb(0x473a30),rgb(0x775842),R()),SLEEPER);
  const float y=-.697;
  block({R(-.036,.036),y-.086,0},{2.535,.172,.24},tie,.007);
  if(i>-43)for(int j=0;j<8;j++){
   float x=R(-1.21,1.21);
   beam({x,y+.0009,R(-.096,.096)},{x*.674f,y+.0007,R(-.106,.109)},.0016,.003,M(0x251e19,SLEEPER));
  }
  for(float s:{-.7525f,.7525f}){
   box({s,y+.01,0},{.326,.021,.192},M(0x633e2d,WEB));
   if(i>=-42)for(float v:{-1.f,1.f}){
    float x=s+.119*v;
    box({s+.083f*v,y+.036,0},{.064,.032,.147},M(0x594537,WEB));
    for(float u:{-.066f,.066f}){
     pipe({x,y+.021,u},{x,y+.04,u},.023,black,8);
     pipe({x,y+.04,u},{x,y+.055,u},.016,M(0x554234,WEB),6);
    }
    V a(s+.061*v,y+.042,-.042),b(s+.108*v,y+.073,0);
    pipe(a,b,.009,M(0x87442c,WEB));pipe(b,a+Z*.084,.009,M(0x87442c,WEB));
   }
  }
  F=old;
 }
 // Two running rails, continuously swept across the joint between tangents.
 for(float x:{-.7525f,.7525f}){
  V prev[20];
  for(int j=0;j<=188;j++){
   float z=21-j*.5;
   V q(axisX(z)+x,-.676,z);
   int i=0;
   for(int sign:{-1,1}){
    V last;
    for(V v:{V(.071,0,0),V(.071,.012,0),V(.015,.025,0),V(.009,.037,0),V(.009,.115,0),V(.033,.126,0),V(.035,.154,0),V(.03,.16,0),V(.021,.164,0),V(0,.165,0)}){
     V a=q+V(v.x*sign,v.y,0);
     if(j&&i%10>0)quad(prev[i-1],prev[i],a,last,i%10>=7?M(0x83898c,CROWN):M(0x693929,WEB));
     if(i%10)prev[i-1]=last;
     last=a;if(i%10==9)prev[i]=a;i++;
    }
   }
  }
 }
}
void poles(){
 M old(0x533f30,CREOSOTE),wire(0x252729,OXIDE),ceramic(0xa5aba0,ENAMEL);
 for(int i=-5;i<=1;i++){
  float z=16*i+.27,x=axisX(z)+3.563;
  V a(x,-1.4,z),b(x+.105,5.94,z);
  pipe(a,b,.155,old,14,.092);
  for(float y:{.17f,4.54f,5.4f,5.8f})pipe({x+.105,y,z},{x+.105,y+.056,z},.127,black,12);
  for(int j=0;j<2;j++){
   float y=5.69-.677*j;
   V base(x+.105,y,z+.149);
   box(base,{1.83,.117,.108},M(0x604b38,WOODX));
   for(float s:{-1.f,1.f})beam(base-X*.0-Y*.556-Z*.045,base+X*(s*.588)-Z*.048,.032,.025,black);
   for(float d:{-.801f,-.516f,.516f,.801f}){
    V p=base+X*d+Y*.07;
    pipe(p,p+Y*.142,.016,black);
    for(float l:{.049f,.083f,.121f})pipe(p+Y*l,p+Y*(l+.032),.052,ceramic,8,.035);
    if(i==1)continue;
    V start=p+Y*.151,last=start;
    for(int k=1;k<=23;k++){
     float u=k/23.f;
     V q=start+V((axisX(z+16)-axisX(z))*u,-(2.57f+d*.26f)*u*(1-u),16*u);
     pipe(last,q,.0076,wire,4,.0076,false);last=q;
    }
   }
  }
 }
 // Fixed station signal, hood, ladder and platform.
 V s(axisX(-12)+2.04,0,-12);
 pipe(s-Y*1.42,s+Y*3.18,.087,M(0x756e5c,PAINTED),12);
 box(s+Y*2.812,{.532,1.287,.256},black);
 for(int i=0;i<3;i++){
  V c=s+V(0,3.224-i*.411,.154);
  pipe(c-Z*.051,c+Z*.06,.193,black,20);
  pipe(c+Z*.061,c+Z*.083,.132,i?M(0x18211c,ENAMEL):M(V(5.43,.047,.004),BULB),24);
  for(int j=0;j<11;j++)quad(c+V(.18*cosf(j*PI/11),.18*sinf(j*PI/11),0),
   c+V(.18*cosf((j+1)*PI/11),.18*sinf((j+1)*PI/11),0),c+V(.18*cosf((j+1)*PI/11),.18*sinf((j+1)*PI/11),.278),c+V(.18*cosf(j*PI/11),.18*sinf(j*PI/11),.278),black);
 }
 for(float x:{-.16f,.16f})pipe(s+V(x,-1.34,-.275),s+V(x,2.453,-.275),.018,black);
 for(int i=0;i<12;i++)pipe(s+V(-.16,i*.305-1,-.275),s+V(.16,i*.305-1,-.275),.015,black);
 box(s+V(0,2.04,-.188),{.684,.065,.683},black);
}
void way(){
 firstSmooth=0;
 // Fine surface for shallow pools, separately formed kerb and ballast bank.
 quilt(169,1176,M(0x928b7f,PLATFORM),[](float u,float v){
  float x=-4.68f+4.35f*u,z=-19+36*v;return V(x,floorY(x,z),z);
 });
 quilt(63,583,M(0x4c4644,GRIT),[](float u,float v){
  float z=-78+102*v,x=axisX(z)-2.94+u*5.88;return V(x,embank(x,z),z);
 });
 for(int i=-16;i<=13;i++){
  float z=1.162*i;
  wornSlab({-.175,-.052,z},{.361,.178,1.156},M(mix(rgb(0x9a9588),rgb(0xb4ac9a),R()),riser),false);
 }
 imprint(0);shoreField();
 panel({-1.966,level,-1.12},X*3.16,Z*31.54,M(0x252f32,WATER));
 box({-2.282,-.731,-1.02},{4.531,1.389,35.86},M(0x5c544a,PLASTER));
 for(int j=0;j<4;j++)for(int i=-21;i<19;i++)
  block({-.073,-.264-.269*j,i*.888f+(j%2)*.444f},{.167,.258,.881},limestone(.52),.016);
 for(int i=0;i<812;i++){
  V p(R(-3.977,-.06),0,R(-8.77,10.63));
  if(fb(p.x*1.738,p.z*1.74,3)>.571f&&R()<.724f)castLeaf(p,R(.399,.92),false);
 }
 for(int j=0;j<51000;j++){
  float z=j<29027?R(-7,10.1):R(-22,17);
  float x=axisX(z)+R(-1.89,2.37);
  float r=R(.013,.059);
  float y=embank(x,z);
  if(abs(x-axisX(z))<1.31&&abs(remainderf(z,.641))<.132f)continue;
  gravel({x,y-.006,z},r);
 }
 sleepers();poles();
}
