// Three-dimensional leaf strips. Curl, venation and desiccation differ
// between the growing tip, middle and basal leaves of a single plant.
void lance(V a,V dir,V side,M mat,float curl,int n){
 V prev[5];
 float len=dir.len(),w0=side.len();
 float turn=cosf(dir.x*146+a.y*79);
 bool broad=n>5;
 if(broad)n=14;
 V spine=dir.cross(side).unit();if(spine.y<0)spine=-spine;
 for(int i=0;i<=n;i++){
  float f=i/float(n);
  V h=a+dir*f+Y*(len*(curl*(f-f*f)+.014f*sinf(f*7)));
  float w=powf(max(0.f,sinf(f*PI)),.76f)*(.78f+.26f*cosf(f*PI));
  V s=(side+spine*(w0*.63f*turn*sinf(3*f)))*w;
  V bow=spine*(w*w0*.328f);
  float irregular=.931f+.088f*cosf(2.93f*i+13.7f*turn);
  V q[5]={h-s*irregular-bow,h-s*.413f-bow*.24f,h,h+s*.413f-bow*.17f,h+s*irregular-bow*1.3};
  if(i){
   for(int k=0;k<4;k+=broad?1:2){
    int j=k+(broad?1:2);
    float dye=(k==0||k==3?.773f:1.04f)*(.682f+.414f*f);
    quad(prev[k],prev[j],q[j],q[k],mat.scale(dye));
    if(broad&&i%2==0&&i<n&&(k==0||k==3))
     tri(prev[2],q[k?4:0]+spine*.0004f,prev[2]+side*.029f+spine*.0003f,mat.scale(1.35));
   }
   if(broad)quad(prev[2],q[2],q[2]+side*.028+spine*.0007f,prev[2]+side*.028+spine*.0007f,mat.scale(1.322));
  }
  copy(q,q+5,prev);
 }
}
void sedge(V p,float h,float age){
 V pull=V(noise(p*.87f)-.44f,0,noise(p*.87f+V(6))-.53f)*1.24;
 for(int i=0,count=R(9,37);i<count;i++){
  float a=2.3999f*i+R(-.48,.48);
  V d=disk(a);
  V q=p+d*R(0,.044);
  float out=R(.17,1.27),r=R(.00164,.0052),l=h*R(.63,1.218);
  bool dry=R()<age;
  V dir=(d*out+pull)*l;
  M m=M(dry?mix(rgb(0x80603c),rgb(0xb39852),R()):mix(rgb(0x334527),rgb(0x9fa94c),R()),LEAF).scale(R(.541,1.14));
  V u,v;
  for(int j=0;j<=6;j++){
   float t=j/6.f;
   V w=q+dir*(t*t)+Y*(l*(1.33*t-(.224+.603*out+(dry?.473:0))*t*t));
   V right=disk(a+PI*.5f+t*1.13f)*(r*(1-t*t));
   if(j)quad(u,v,w+right,w-right,m.scale(.47f+.76*t));
   u=w-right;v=w+right;
  }
 }
}
void frond(V p,float h){
 int cnt=R(6,15);
 for(int i=0;i<cnt;i++){
  V d=disk(2.4f*i+R(-.244,.295)),v=d.cross(Y);
  float l=h*R(.62,1.26),reach=R(.47,1.15),arc=R(.89,1.58);
  auto curve=[&](float t){return p+d*(t*l*reach)+Y*(l*(arc*t-(reach-.07)*t*t));};
  int n=12+int(l*19);
  M m=M(mix(rgb(0x2b5520),rgb(0x91b43d),R()),LEAF).scale(R(.62,1.121));
  for(int j=0;j<n;j++){
   float t=j/float(n);
   V q=curve(t),next=curve((j+1.f)/n);
   float r=.0027f*(1-.81f*t);
   quad(q-v*r,q+v*r,next+v*r,next-v*r,m);
   if(j<3)continue;
   for(int s:{-1,1}){
    float len=l*R(.114,.186)*powf(sinf(PI*t),.766f)*(1-.36f*t);
    V along=(next-q).unit();
    V at=mix(q,next,s<0?.49f:.04f);
    lance(at,(v*s+along*(.31f+t*.48f)+Y*R(-.27,.21))*len,along*(.483f*l/n),m.scale(R(.78,1.19)),R(.23,.63),3);
   }
  }
 }
}
void rosette(V p,float h){
 V axis=disk(R(0,TAU));
 for(int i=0,n=R(5,12);i<n;i++){
  V dir=disk(i*2.399+R(-.36,.36));
  float r=h*R(.38,1.16);
  V a=dir+axis*.42+Y*R(.088,.911);
  lance(p,a*r,dir.cross(Y)*(r*R(.133,.264)),M(mix(rgb(0x254622),rgb(0x719233),R()),LEAF),R(.671,2.044),6);
 }
}
void flora(){
 // Light access drops below the maple. Growing sites are clustered, with
 // exclusion radii set by adult spread. Tussocks colonise the wet edge.
 vector<float> occupied(300*450);
 for(int i=0;i<9400;i++){
  V a(R(-5.98,5.95),0,R(-8.13,8.16));
  float x=abs(a.x+.29f);
  float h=ground(a),forest=fbm(a*.96f,4);
  if(h<.008||h>1.11||x<1.4)continue;
  float shade=remap(4.26,.74,(a-foot).len());
  float damp=remap(.21,.02,h);
  float colony=remap(.356,.65,forest+.05f*shade+.037f*damp);
  if(R()>colony*remap(1.4,3.1,x))continue;
  if(h>.31f&&a.z>-5.39f)continue;
  if(a.z< -5.39f&&x<2.41)continue;
  float wide=R(.1,.456)*(.51+colony*.71);
  if(a.z>6.15)wide*=.74;
  int ix=(a.x+6)*25,iz=(a.z+9)*25;
  if(occupied[ix+300*iz]>.42f)continue;
  for(int j=-7;j<=7;j++)for(int k=-7;k<=7;k++){
   int u=ix+j,v=iz+k;
   if(u<0||u>=300||v<0||v>=450)continue;
   occupied[u+300*v]+=max(0.f,1.f-sqrtf(j*j+k*k)/(.04f+wide*20));
  }
  a.y=h-.024f;
  float roll=R();
  if(a.z< -5.41&&x<3.46)wide*=.56;
  if(roll<.047f+.087f*shade&&wide>.2)frond(a,wide*1.34);
  else if(roll<.48f+.22f*shade)rosette(a,wide*.53f);
  else sedge(a,wide,R(.024,.314));
 }
}
