M limestone(float tone=1){
 float u=R();
 return M(mix(rgb(0x787366),rgb(0xafa082),u)*tone,masonry);
}
// Each stone is an irregular chamfered solid, not a repeated normal map.
void block(V p,V size,M m,float wear=.038f){
 V d=size*.5f;
 float w=min(wear,min(d.x,min(d.y,d.z))*.43f);
 V prev[8];
 float cut[4];for(auto &c:cut)c=R(.4,2.4)*w;
 for(int h=0;h<4;h++){
  V pts[8];
  for(int i=0;i<8;i++){
   int j=i/2;
   float u=j==1||j==2?1:-1,v=j>=2?1:-1;
   float a=(h==0||h==3)?w*R(.38,1.24):0;
   float trim=min(cut[j],min(d.x,d.z)*.65f);
   V q(u*(d.x-a-((i+1)%4>=2?trim:0)),h<2?-d.y:d.y,v*(d.z-a-((i+1)%4>=2?0:trim)));
   if(h==1||h==2)q.y+=w*(h==1?1:-1)*R(.44,1.32);
   pts[i]=p+q+V(R(-.14,.14),R(-.14,.14),R(-.14,.14))*w;
  }
  for(int i=0;i<8;i++){
   int j=(i+1)%8;
   if(h)quad(prev[i],prev[j],pts[j],pts[i],m);
   if(h==0||h==3)tri(p+Y*(h?d.y:-d.y),pts[i],pts[j],m);
  }
  copy(pts,pts+8,prev);
 }
}
void radial(V p,V x,V y,float inner,float outer,float thickness,float a,float b,M m){
 V z=x.cross(y).unit();
 auto point=[&](float angle,float r,float dep){return p+(x*cosf(angle)+y*sinf(angle))*r+z*dep;};
 for(int i:{-1,1}){
  float h=thickness*.5f*i;
  quad(point(a,inner,h),point(a,outer,h),point(b,outer,h),point(b,inner,h),m);
  float r=i<0?inner:outer;
  quad(point(a,r,h),point(a,r,-h),point(b,r,-h),point(b,r,h),m);
  float t=i<0?a:b;
  quad(point(t,inner,h),point(t,outer,h),point(t,outer,-h),point(t,inner,-h),m);
 }
}
void arch(V base,float r,float wall,float depth,int segments,bool fill,float height,float broken=1){
 float center=r*.64f,R0=r+center,end=acosf(center/R0);
 for(int sign:{-1,1}){
  V u=X*sign,c=base-u*center;
  for(int i=0;i<segments;i++){
   if(i+.01>segments*broken)continue;
   float a=end*i/segments,b=end*(i+1)/segments;
   auto ray2=[&](float t){return u*cosf(t)+Y*sinf(t);};
   auto at=[&](float t,float k){return c+ray2(t)*(R0+k);};
   M m=limestone(R(.8,1.32));
   radial(c,u,Y,R0,R0+wall,depth*R(.982,1.013),a+.001,b-.001,m);
   if(wall>.24f){
    radial(c,u,Y,R0+.01,R0+.087,depth+.136,a+.001,b-.001,m.scale(.92));
    radial(c,u,Y,R0+wall-.086,R0+wall-.01,depth+.09,a+.001,b-.001,m);
    for(int side:{-1,1}){
     V v=Z*(side*(depth*.5+.052));
     pipe(at(a,.146)+v,at(b,.146)+v,.061,m,10,.061,false);
     pipe(at(a,wall-.007)+v,at(b,wall-.007)+v,.038,m,8,.038,false);
    }
   }else if(wall>.09)
    pipe(at(a,.01)+Z*(depth*.5),at(b,.01)+Z*(depth*.5),.044,m,8,.044,false);
   if(fill){
    V A=at(a,wall-.011),B=at(b,wall-.011);
    if(i==segments-1)B.x=base.x;
    for(int side:{-1,1}){
     V z=Z*(side*depth*.424);
     quad(A+z,B+z,V(B.x,height,B.z)+z,V(A.x,height,A.z)+z,m.scale(.84));
    }
   }
  }
 }
}
void drum(V p,float y,float h,float r,float top,M m,int n=20){
 pipe(p+Y*y,p+Y*(y+h),r,m,n,top);
}
void pier(V p,float h,bool fractured){
 float scale=h/4.68;
 for(int i=0;i<3;i++){
  float r=1.69-.161*i;
  block(p+Y*(.105+.21*i),{r,.204f,r},limestone(),.049);
 }
 int n=10;
 for(int i=0;i<n;i++){
  float y=.63+i*.34;
  if(fractured&&y>h)break;
  M m=limestone();
  float rad=.498f+R(-.009,.009);
  drum(p,y,.335,rad,rad-.006,m,24);
  for(int j=0;j<8;j++){
   if(fractured&&i*.34+.88>h&&R()<.55)continue;
   V e=disk(j*PI/4);
   float r=j%2?.108f:.159f;
   V q=p+e*(j%2?.454f:.488f);
   drum(q,y,.332,r*R(.96,1.03),r,m.scale(R(.85,1.14)),12);
   if(i==0||i==9)drum(q,y+(i?.27:0),.058,r*1.13,r*1.17,m,12);
  }
 }
 if(fractured)return;
 float profile[]={.663,.696,.64,.63,.79,.813,.798,.824,.872};
 for(int k=0;k<8;k++)
  drum(p,4.03+k*.061,.061,profile[k],profile[k+1],limestone(1.07),24);
 for(int j=0;j<18;j++){
  V d=disk(j*TAU/18);
  pipe(p+d*.616+Y*4.148,p+d*.8+Y*4.385,.064,limestone(),7,.091);
 }
 block(p+Y*4.593,{1.794,.167,1.794},limestone(1.12),.037);
}
void wallRun(V p,float width,int rows,bool ruin){
 for(int j=0;j<rows;j++){
  float x=-width/2;
  while(x<width/2-.02){
   float w=min(width/2-x,R(.54,1.28));
   if(!ruin||j<rows-3||fb(x*.42+p.z*.13,j*.1)>.28+(j-rows+3)*.122)
    block(p+V(x+.5f*w,.188+j*.379,R(-.029,.03)),{w-.012f,.369f,R(.67,.78)},limestone(),.029);
   x+=w;
  }
 }
}
void wheelWindow(){
 V c(0,8.64,-12.1);
 float r=3.06;
 for(int i=0;i<80;i++){
  float a=TAU*i/80,b=TAU*(i+1)/80;
  auto dir=[&](float a){return V(cosf(a),sinf(a),0);};
  V x=dir(a),y=dir(b);
  for(int s:{-1,1}){
   V d=c+Z*(s*.414);
   quad(d+x*r,d+y*r,d+y*(3.61f/max(abs(y.x),abs(y.y))),d+x*(3.61f/max(abs(x.x),abs(x.y))),limestone(.84));
  }
  radial(c,X,Y,r-.406,r+.008,.964,a+.0009,b-.0009,limestone(1.16));
 }
 for(float r:{2.646f,2.779f,3.03f})
  ring(c+Z*.49,X,Y,r,.066,limestone(),88);
 c=c+Z*.29;
 for(float rad:{.46f,.594f,1.53f,2.597f})ring(c,X,Y,rad,.073,limestone(1.17),64);
 for(int i=0;i<12;i++){
  float ang=i*TAU/12;
  V x(cosf(ang),sinf(ang),0),y=Z.cross(x);
  auto m=limestone(1.18);
  V q=c+x*2.058;
  ring(q,X,Y,.491,.058,m,28);
  for(int j=0;j<4;j++){
   float t=j*PI/2;
   ring(q+(x*cosf(t)+y*sinf(t))*.268,x,y,.185,.038,m,15);
  }
  V v=(x*cosf(PI/12)+y*sinf(PI/12));
  pipe(c+v*.56,c+v*2.617,.057,m,10);
  for(float y:{.653f,1.47f,2.53f})pipe(c+v*(y-.049),c+v*(y+.049),.098,m,10);
  ring(c+x*1.198,x,y,.287,.045,m,22);
  for(int s:{-1,1})pipe(c+x*.583,c+x*1.139+y*(s*.279),.044,m);
 }
 for(int i=0;i<8;i++)ring(c+V(.278*cosf(i*PI/4),.278*sinf(i*PI/4),0),X,Y,.142,.033,limestone(),16);
}
void ruins(){
 for(int s:{-1,1}){
  for(int i=0;i<6;i++){
   V p(s*5.38,0,8-i*5);
   pier(p,4.68,false);
   if(i==5)break;
   Frame saved=place(p-Z*2.5,Z,Y,-X);
   bool open=(s<0&&i==1)||(s>0&&i==0);
   arch({0,4.67,0},1.935,.557,1.085,15,!open,8.47,open?.36:1);
   if(!open){
    wallRun({0,8.46,0},5,6,true);
    block({0,8.52,0},{5,.162,1.26},limestone());
    for(float x:{-2.19f,2.19f})box({x,6.54,0},{.621,3.76,.788},limestone(.75));
   }
   F=saved;
  }
  for(int j=0;j<6;j++){
   V p(s*9.97,0,8-j*5);
   wallRun(p,1.26,18,true);
   box(p+Y*2.86,{.95,5.763,.72},limestone(.59));
   if(j==5)break;
   Frame q=place(p-Z*2.5,Z,Y,-X);
   wallRun({},5,3,false);
   box({0,.55,0},{5.01,1.1,.51},limestone(.73));
   for(float x:{-1.66f,0.f,1.66f}){
    arch({x,4.828,0},.707,.142,.59,9,true,6.15);
    for(float u:{-.76f,.76f})box({x+u,2.966,0},{.137,3.76,.5},limestone());
   }
   wallRun({0,6.14,0},5,6,true);F=q;
  }
 }
 for(int j=-1;j<=1;j++){
  float x=j*2.4;
  arch({x,3.54,-12.1},.937,.262,.92,12,true,5.11);
  for(float k:{-1.f,1.f}){
   V p(x+k*1.075,0,-12.1);
   wallRun(p,.285,9,false);
   pipe(p+Z*.442,p+Z*.442+Y*3.54,.117,limestone(),16);
  }
  if(j)for(float k:{-1.f,1.f})pipe({x+k*.32,.84,-12.1},{x+k*.32,4.71,-12.1},.056,limestone());
 }
 wheelWindow();
 for(int k:{-1,1}){
  wallRun({k*4.89f,0,-12.1},2.58,35,true);
  wallRun({k*7.92f,0,-12.1},4.4,19,true);
  box({k*7.92f,2.981,-12.1},{4.42,5.965,.49},limestone(.62));
  for(int i=0;i<23;i++){
   V p(k*3.91,.256+i*.52,-11.34);
   block(p,{.72,.517,.864},limestone(.89));
   pipe(p-Y*.254+Z*.371,p+Y*.254+Z*.371,.193,limestone(),16);
  }
 }
 wallRun({0,12.22,-12.1},8.52,4,false);
 for(int i=0;i<5;i++){
  float w=6.413-i*1.14;
  wallRun({.61f,13.736f+i*.379f,-12.14f},w,1,false);
 }
 for(int j=0;j<26;j++){
  float x=R(-2.74,3.71);
  float y=13.826f+max(0.f,(3.23f-abs(.61f-x))*.557f);
  block({x,y,-12.15},{R(.24,.65),R(.251,.578),R(.38,.68)},limestone(.86),.078);
 }
 for(float y:{5.073f,12.231f})block({0,y,-12.1},{8,.196,1.137},limestone());
}
