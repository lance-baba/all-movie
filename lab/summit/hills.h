float bankHeight(float x,float z){
 float r=abs(x-axisX(z));
 float clear=remap(-.12,-2,x)*remap(-26,-14,z)*remap(21,13,z);
 float f=fb(.26f*x,.26f*z,5);
 float bank=remap(1.77,3.26,r);
 return mix(-1.212f+(1-bank)*(-.16f)+bank*(.29f+.28f*f)+max(.0f,r-4.2f)*(.11f+.38f*f)+.721f*(f-.5f)*bank
  +remap(5.05,12,r)*(1.6f+2.79f*sinf(z*.19f+x*.121f))*.53f, -1.28f+max(-x-9.63f,0.f)*(.14f+.297f*fb(x*.34,z*.244,6)),clear);
}
void pine(V base,float h,float width,bool distant){
 float start=R(.11,.53);
 if(distant)h*=.81f;
 V axis=Y*h+disk(R(0,TAU))*.064*h,top=base+axis;
 V tint=mix(rgb(0x142e2a),rgb(0x4a6034),R());
 if(!distant)pipe(base,top,.024*h,trunk,7,.006f,false);
 int n=distant?19:231;
 for(int j=0;j<n;j++){
  float f=(.36f+j)/(n+1.f);
  float t=start+f*(1-start);
  V d=disk((j+1)*2.401f+R(-.29,.29));
  V p=base+axis*t;
  float len=width*(1.01-f)*R(.44,1.39);
  V tip=p+d*len-Y*h*R(.013,.083)*(1-f);
  V u=d.cross(Y);
  M ink=M(tint*(.73f+.53f*f)*R(.72,1.07),distant?FIR:LEAF);
  if(distant){
   // Tree tips must taper at a branch scale. Form a fan with distinct teeth.
   float width=len*.41f+.011*h;
   V collar=p+Y*h*.046;
   for(int m=0;m<5;m++){
    V q=mix(p,tip,(m+.41f)*.2f);
    float r=width*(.8f-.105f*m);
    V apex=q+d*(r*.56f)-Y*r*.41f;
    tri(collar+u*r*.47f,apex-u*r,apex+u*r,ink);
    tri(q-u*r*.131,apex+Y*r*.46,p-Y*h*.077,ink);
    collar=q+Y*r*.395;
   }
  }else{
   tri(p+Y*.0165,p-Y*.021,tip,trunk);
   for(int k=0;k<12;k++){
    V q=mix(p,tip,(k+.5f)/12.f);
    V end=q+(d*.127+Y*R(-.258,.121)+u*((k%2?1:-1)*R(.054,.22)))*(.27f*len+.77f);
    tri(q-u*.064,q+u*.059,end,ink);
    tri(q-Y*.056,q+Y*.054,end,ink);
   }
  }
 }
}
void mountains(){
 // Concentric ridgelines extruded into slopes with their own ravines and treelines.
 for(int j=0;j<4;j++){
  float r=52+j*48;
  auto peak=[&](float a,float t){
   V w=V(sinf(a),0,-cosf(a));
   float x=w.x,z=w.z;
   float ridge=fb(7*x+j*17,z*7+8,7);
   float flank=fb(18*x+j*3+t*.98,18*z+t*.818,6);
   float height=(.064f+.071f*j+.284f*(ridge-.38f)+.093f*(flank-.5f));
   height+=.067f*sinf(6*a+1.08*j)+.11f*remap(.046,.647,abs(x));
   float l=r*(.821f+.24f*t+.35f*(flank-.535f));
   // Keep the valley open along the railway instead of intersecting it with the first ridge.
   float notch=j==0?remap(.01f,.203f,x)*remap(.64f,.31f,x)*remap(-.43,-.92,z):0;
   float gully=fb(x*57+t*2.9f,z*45+t*1.24f,4);
   float profile=(height*r+3)*t-2.f-11*(1-t)-notch*18.f;
   return w*(l+r*.092f*(gully-.5f))+Y*profile;
  };
  int n=1863;
  V line[21];
  for(int k=0;k<=n;k++){
   float a=-PI+k*TAU/n;
   V last;
   for(int i=0;i<=20;i++){
    V p=peak(a,.05f*i);
    float tint=fb(p.x*.112f,p.z*.112f,4);
    M m=M(mix(rgb(0x183432),rgb(0x52644e),tint),CRAG);
    if(k&&i)quad(line[i-1],line[i],p,last,m);
    if(i)line[i-1]=last;
    if(i==20)line[i]=p;
    last=p;
   }
   if(j<=1&&k%2){
    float check=last.y+(j==0?remap(.01f,.203f,sinf(a))*remap(.64f,.31f,sinf(a))*remap(-.43,-.92,-cosf(a))*18.f:0.f);
    if(check>0)pine(last-Y*.7,R(1.11,3.14),R(.421,1.07),true);
   }
  }
 }
}
void dogwood(V base,float h){
 V a=base+V(-.092,.29*h,.192),b=base+V(.321,.628*h,-.236);
 pipe(base,a,h*.033,trunk,14,h*.028);
 pipe(a,b,h*.029,trunk,11,h*.017);
 for(int i=0;i<8;i++){
  float t=.057f+i*.133;
  V p=mix(a,b,t);
  V d=disk(i*2.4+base.x);
  V dir=(d*R(.106,.238)+Y*R(.144,.231))*h;
  limb(p,dir,.0148*h,3,false);
 }
}
void blossom(V p,float h,bool pink){
 V top=p+Y*h+disk(R(0,6.28))*h*.38f;
 V q=(p+top)*.5f+X*.036;
 pipe(p,q,.0026,M(0x3a5521,LEAF),3);pipe(q,top,.0018,M(0x839541,LEAF),3);
 V m=(Y+ball()*.76f).unit(),right=ortho(m),u=m.cross(right);
 float r=R(.014,.039);
 for(int i=0;i<9;i++){
  float a=TAU*i/9;
  V d=right*cosf(a)+u*sinf(a),v=m.cross(d);
  V b=top+(d+m*R(-.16,.61))*r;
  M col=M(pink?0xe65e50:0xece4d8,LEAF);
  V q=(top+b)*.5+v*r*.253,t=(top+b)*.5-v*r*.232;
  V e=b+m*r*.09;
  quad(top,q,e,t,col);tri(q,e+v*r*.142,e,col);tri(t,e-v*r*.147,e,col);
 }
 oval(top,r*.29,M(0xff9d11,LEAF),6);
}
void valley(){
 mountains();
 for(int j:{-1,1}){
  auto pos=[&](float u,float v){
   float z=-62+91*v,x=axisX(z)+j*(1.76+u*(37+max(0.f,-z)*.46f));
   return V(x,bankHeight(x,z),z);
  };
  for(int y=0;y<360;y++)for(int x=0;x<80;x++){
   auto at=[&](int i,int k){return pos(i/80.f,k/360.f);};
   quad(at(x,y),at(x+1,y),at(x+1,y+1),at(x,y+1),M(0x3c3425,TURF));
  }
  for(int k=0;k<1503;k++){
   V p=pos(R(.228,1),R());if(j<0&&p.x>-13.4&&p.z>-18){p.x-=6;p.y=bankHeight(p.x,p.z);}
   float h=R(4.6,12);
   pine(p-Y*1.86,h,R(.165,.258)*h,true);
  }
  for(int k=0;k<78;k++){
   V p=pos(R(.096,.51),R(.19,.967));
   if(j<0&&p.x>-12&&p.z>-16)continue;
   pine(p-Y*.63,R(4.5,12),R(.79,2.212),false);
  }
  for(int k=0;k<29;k++){
   V p=pos(R(.084,.255),R(.147,.967));
   if(j<0&&p.z>-14)continue;
   dogwood(p-Y*.5,R(3.91,8.9));
  }
  for(int k=0;k<8950;k++){
   float z=R(-33,15),x=axisX(z)+j*(R(1.337,2.29)+sq(R())*6);
   if(j<0&&z>-17&&x<.057)continue;
   float y=max(bankHeight(x,z),abs(x-axisX(z))>2.91?-2.f:embank(x,z));
   V p(x,y-.058,z);
   float shade=fb(x*1.26,z*1.47,4);
   float h=.221f+1.08f*sq(shade);
   h*=R(.39,1.35)*remap(1.36,2.78,abs(x-axisX(z)));
   if(h<.035||R()>shade*1.46f)continue;
   int choice=R(0,160);
   if(choice<2&&h>.224f&&abs(z)<12)frond(p,h);
   else if(choice<13&&abs(z)<18)rosette(p,h*.637);
   else sedge(p,h,R(.095,.53));
   if(choice>142&&h>.143){
    for(int i=0;i<8;i++)blossom(p+disk(i*2.399)*R(.017,.188),h*R(.614,1.22),choice<150);
   }
  }
 }
 unsigned oldseed=seed;
 for(int i=0;i<37;i++){
  float x=R(-10,-4.91),z=R(-20,-8);
  V p(x,bankHeight(x,z)-.22,z);
  if(i%4==0)dogwood(p,R(3.57,6.11));
  else pine(p,R(3.2,7.98),R(.84,1.6),false);
 }
 for(int i=0;i<233;i++){
  float x=R(-4.48,-.21),z=R(-18.9,-15.95);
  V p(x,floorY(x,z)-.028,z);
  sedge(p,R(.14,.326),R(.11,.52));
 }
 seed=oldseed;
 for(int i=0;i<14;i++){
  float z=R(-17.7,-7.62),x=R(-3.8,-.48);
  V p(x,floorY(x,z)-.038,z);
  if(z<-11.9)rosette(p,R(.035,.132));
  else sedge(p,R(.047,.112),.54);
 }
 for(float z:{-4.375f,1.28f,4.871f,7.87f}){
  V p(-3.799,.033,z);
  M terra(0x994b31,CLAY);
  pipe(p,p+Y*.289,.134,terra,64,.193);
  pipe(p+Y*.241,p+Y*.29,.21,terra,64,.21);
  pipe(p+Y*.29,p+Y*.295,.167,black,64);
  for(int i=0;i<13;i++){
   V q=p+Y*.294+disk(i*2.399)*R(.001,.138);
   rosette(q,R(.101,.21));
   for(int j=0;j<4;j++)blossom(q,R(.159,.323),z>0);
  }
 }
}
