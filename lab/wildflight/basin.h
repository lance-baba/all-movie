// Metres. Non-uniform triangulation resolves the foreground without tiling the horizon.
int gridW,gridH,gridStart,woodStart;
vector<V> points;
vector<float> basin;
constexpr int CANOPY=31;
float peak(float x,float z){
 float a=x*.00039f,b=z*.00039f;
 float u=a+.295f*(fb(a*2,b*2,6)-.5f),v=b+.21f*(fb(b*1.5,a*1.5+2)-.5f);
 float summit=0;
 for(V p:{V(-1120,3490,-3640),V(88,3920,-5110),V(1260,3910,-4360),V(1390,2770,-2540),V(-1570,2460,-1420),V(50,3440,-7960),V(-1890,3780,-9040),V(2740,4050,-10400),V(925,1970,-2130)}){
  float dx=u*2564-p.x,dz=v*2564-p.z;
  float s=max(abs(dx*.85f+dz*.43f),abs(.86f*dz-.49f*dx));
  summit=max(summit,p.y-.85f*s-.316f*min(abs(dx),abs(dz)));
 }
 float ribs=ridge(5*u+v*.8f,2*v+.32f*u,7);
 float detail=ridge(15*u-2*v,7*v+3*u,5);
 float uplift=274*(ribs-.4)+76*(detail-.42)+27*(fb(a*67,b*79,4)-.5);
 float floor=835+470*fb(a*.72,b*1.1)+75*fb(a*3,b*5);
 float h=max(floor,summit+uplift);
 float seam=.5+.5*sin(h*.051+11*u+18*v+fb(u*16,v*10)*3.8);
 return h+8*(seam-.5)*remap(1500,2450,h);
}
float sandSea(float x,float z){
 // Transverse dunes and crossing secondary trains. Varying curvature creates horns.
 float u=x*.0091f-z*.0038f,v=z*.0091f+x*.0038f;
 float p=fb(u*.54,v*.54),g=fb(u*1.2+2,v*.83);
 float warp=1.31*(p-.5)+.16*(g-.5)+.22*sin(4.3*v+.6*u+3*p);
 auto slip=[](float t,float edge){
  t-=floorf(t);
  float up=t/edge,lee=(1-t)/(1-edge);
  // Rounded cusp, smooth tangent on both sides of the slip face.
  float delta=abs(lee-up);
  return powf(sat(min(up,lee)-.25f*.114f*sq(sat(1-delta/.114f))),1.26f);
 };
 float h=slip(u+warp,.771+.092*(p-.5));
 float f=fb(.78*v,.9*u,4);
 float cross=slip(2.51*(u+warp*.61)+1.32*v+f,.72);
 float foot=12+64*fb(u*.32+4,v*.47,5);
 return foot+(11+16*f)*h+cross*(2.4+3*g)*(1-.83*h)+1.07*(fb(u*5,v*6)-.49)+.14*(fb(u*15,v*19)-.48);
}
float karst(float x,float z){
 // Separate limestone towers. Broad shallow carbonate platforms survive around the spires.
 float q=fb(x*.0042+6,z*.0053)-.5,w=fb(z*.0043,x*.0061)-.5;
 float X=x+68*q,Z=z+87*w;
 float bed=-70;
 for(V p:{V(-348,224,-432),V(-196,117,-571),V(-124,48,-659),V(279,248,-1191),V(358,242,-1022),V(-450,329,-1580),V(62,176,-1893),V(-25,68,-831),V(198,92,-441),V(271,129,-370),V(348,836,-3930),V(-12,42,-1035)}){
  float u=(X-p.x)/p.y,v=(Z-p.z)/p.y;
  float a=u+.46*v,b=.76*v-.22*u;
  float d=sqrtf(a*a+b*b)+q*.27f;
  float t=p.y*(1-d);
  float ground=p.y*(.965f-.65f*d-.34*d*d)-.16f*p.y;
  float lip=.78*t-7;
  float shelf=-1.6f-.009f*max(0.f,-t)-33*remap(20+58*w,134+55*w,-t);
  bed=max(bed,max(min(ground,lip*2.1f),shelf));
 }
 float stone=ridge(.027*x,.023*z,6);
 float v=fb(x*.041,z*.041,5);
 float depth=bed+3.4*q+1.4*(v-.5)+.97*(fb(.46*x,.31*z,4)-.5)-7.5*remap(.44,.74,fb(x*.011,z*.013));
 return depth+(35*(stone-.44)+7*(v-.5)+4*(fb(x*.2,z*.18)-.5))*remap(-2,34,depth);
}
// D8 drainage with catchment area in square metres. Distribute cuts to channel banks.
void drain(){
 const int stride=gridW+1;
 vector<int> index;basin.assign(points.size(),0);
 for(int j=1;j<gridH;j++)for(int i=1;i<gridW;i++){
  int k=i+stride*j;index.push_back(k);
  basin[k]=abs((points[k+1].x-points[k].x)*(points[k+stride].z-points[k].z));
 }
 sort(index.begin(),index.end(),[](int i,int j){return points[i].y>points[j].y;});
 vector<float> cut(points.size());
 for(int k:index){
  float slope=0;int dest=k;
  for(int a:{-stride,0,stride})for(int b:{-1,0,1})if(a||b){
   V dp=points[k]-points[k+a+b];
   float s=dp.y/sqrtf(sq(dp.x)+sq(dp.z));
   if(s>slope){slope=s;dest=k+a+b;}
  }
  float flow=log1pf(basin[k]/(zone==2?1070.f:41.f));
  if(dest!=k)basin[dest]+=basin[k];
  basin[k]=sat(flow*.233);
  float amount=flow*remap(.05,.86,slope)*(zone==2?4.85:1.27)*remap(2,31,points[k].y);
  cut[k]+=amount;
  for(int i:{1,-1,stride,-stride})cut[k+i]+=amount*.19;
 }
 for(int k:index)points[k].y-=cut[k];
}
int stems=0;
void crowns(){
 seed=9137331;
 int w=gridW+1;
 // Roots barycentrically anchored on actual triangles. Avoid permanent surf and bare cliffs.
 for(int j=1;j<gridH;j++)for(int i=1;i<gridW;i++){
  int k=j*w+i;
  V a=points[k],b=points[k+1],c=points[k+w+1];
  if(a.y<3.5||a.z<-2200||abs(a.x)>1000)continue;
  V n=(b-a).cross(c-a).unit();
  float size=remap(.12,.66,n.y)*remap(1.5,6,a.y);
  float area=(b.x-a.x)*(a.z-c.z);
  float density=size*remap(.16,.51,fb(a.x*.026,a.z*.027,4));
  int count=min(7,int(R()+area*density/(a.z<-1300?52:12)));
  for(int t=0;t<count;t++){
   float u=R(),v=R();V base=a+(b-a)*max(u,v)+(c-b)*min(u,v);
   if(base.y<3.1)continue;
   float tall=R(3,11)*(.53+.58*size)*(.81+.41*fb(base.x*.031,base.z*.029,3));
   V top=base+Y*(tall*.68)+n*(tall*.18);
   float r=tall*R(.22,.54);
   M m(mix(V(.013,.043,.013),V(.214,.307,.043),R(.06,.98)*R(.25,1)),CANOPY);
   pipe(base-Y*.43,top,tall*.031,M(0x4a3522,BARK),3,.08,false);
   stems++;
   for(int l=0;l<(a.z<-1120?1:3);l++){
    V mid=top+disk(l*2.39+u*6.28)*(r*l*.35)-Y*(l*r*.19);
    V apex=mid+Y*r*R(.68,1.36),bottom=mid-Y*(r*1.23);
    V first,last;
    for(int j=0;j<=6;j++){
     V f=j==6?first:mid+disk(1.0472*j+v)*(r*R(.55,1.27))+Y*(r*R(-.23,.25));
     if(j){tri(apex,f,last,m.scale(R(.76,1.3)));tri(bottom,last,f,m.scale(.69));}
     else first=f;
     last=f;
    }
   }
  }
 }
 fprintf(stderr,"rooted crowns %d\n",stems);
}
void terrain(){
 gridW=zone==2?938:zone==4?866:1096;
 gridH=zone==2?1172:zone==4?1030:1244;
 float extent=zone==2?5360:zone==3?1060:1630;
 int w=gridW,h=gridH;
 points.resize((w+1)*(h+1));
 #pragma omp parallel for schedule(dynamic,8)
 for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
  float a=2.f*i/w-1,b=j*1.f/h;
  float x=a*((zone==3?.076f:.355f)+.964f*a*a)*extent,z=((zone==3?.069f:.103f)-b*((zone==3?.112f:.339f)+2.31*b*b))*extent;
  points[i+(w+1)*j]=V(x,zone==2?peak(x,z):zone==3?sandSea(x,z):karst(x,z),z);
 }
 basin.resize(points.size());
 if(zone!=3)drain();
 else {
  // Wind relaxes sub-cell kinks. Filter at a local radius, not in screen space.
  vector<float> next(points.size());
  for(int it=0;it<6;it++){
   for(int j=1;j<h;j++)for(int i=1;i<w;i++){
    int k=i+(w+1)*j;
    next[k]=points[k].y*.34f+.165f*(points[k+1].y+points[k-1].y+points[k-w-1].y+points[k+w+1].y);
   }
   for(int j=1;j<h;j++)for(int i=1;i<w;i++)points[i+(w+1)*j].y=next[i+(w+1)*j];
  }
 }
 gridStart=sets[0].tri.size();
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=i+j*(w+1);
  quad(points[k],points[k+1],points[k+w+2],points[k+w+1],M(zone==2?0xacaeae:zone==3?0xca9658:0x356025,ROCK));
 }
 woodStart=sets[0].tri.size();
 if(zone==4){crowns();panel({0,0,0},X*24000,Z*26000,M(0x23586b,WATER));}
}
