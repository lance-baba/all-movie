// World units in metres. Keep sight-line geometry and the contact surface
// together. The canopy never participates in the ground raster.
constexpr int riser=30,pebble=31,loam=32,cambium=33,lichen=34,fallen=35,stalk=36;
constexpr float level=.018f;
const V foot(3.532,.114,-1.19);
const int rx=1800,rz=3000;
constexpr float res=150.f;
vector<float> altitude(rx*rz,-.2f),shore(rx*rz,.14f);
inline int cell(float x,float z){
 return clamp(int((x+6)*res),0,rx-1)+rx*clamp(int((z+9)*res),0,rz-1);
}
float ground(V p){return altitude[cell(p.x,p.z)];}
float margin(V p){return shore[cell(p.x,p.z)];}
void imprint(size_t start){
 for(size_t i=start;i<sets[0].tri.size();i++){
  Face t=sets[0].tri[i];
  if(sets[0].mat[i].k==WATER||min({t.a.y,t.b.y,t.c.y})>1.68f)continue;
  V a=(t.a+V(6,0,9))*res,b=(t.b+V(6,0,9))*res,c=(t.c+V(6,0,9))*res;
  int x0=max(0,int(min({a.x,b.x,c.x}))),x1=min(rx-1,int(max({a.x,b.x,c.x})));
  int z0=max(0,int(min({a.z,b.z,c.z}))),z1=min(rz-1,int(max({a.z,b.z,c.z})));
  V u=b-a,v=c-a;
  float det=u.x*v.z-v.x*u.z;if(abs(det)<1.e-8f)continue;
  for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
   float i=x+.5f-a.x,j=z+.5f-a.z;
   float s=(i*v.z-j*v.x)/det,h=(u.x*j-u.z*i)/det;
   if(s<0||h<0||s+h>1)continue;
   float& y=altitude[z*rx+x];
   y=max(y,(a.y+s*u.y+h*v.y)/res);
  }
 }
}
void shoreField(){
 for(int i=0;i<rx*rz;i++)if(altitude[i]>=level)shore[i]=0;
 for(int dir:{1,-1})for(int j=1;j<rz-1;j++)for(int i=1;i<rx-1;i++){
  int a=dir==1?j*rx+i:rx*rz-1-j*rx-i;
  shore[a]=min({shore[a],shore[a-dir]+1/res,shore[a-dir*rx]+1/res,
   shore[a-dir*(rx-1)]+1.414f/res,shore[a-dir*(rx+1)]+1.414f/res});
 }
}
// Precompute angle-aware edge normals on smooth, displaced meshes only.
struct Patch{V a,b,c;};
vector<Patch> blend;
size_t firstSmooth;
template<class Fn>void quilt(int nx,int ny,M mat,Fn sample,bool wraps=false){
 int stride=nx+1;
 vector<V> v(stride*(ny+1)),n(v.size());
 for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)
  v[j*stride+i]=sample(i/float(nx),j/float(ny));
 for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
  int a=j*stride+i;
  V u=v[a+(i<nx?1:wraps?1-nx:0)]-v[a+(i>0?-1:wraps?nx-1:0)];
  V w=v[a+(j<ny?stride:0)]-v[a-(j>0?stride:0)];
  n[a]=u.cross(w).unit();
 }
 for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
  int a=j*stride+i,b=a+stride;
  quad(v[a],v[a+1],v[b+1],v[b],mat);
  blend.push_back({n[a],n[a+1],n[b+1]});
  blend.push_back({n[b+1],n[b],n[a]});
 }
}
float rill(V p){
 float s=p.x+.036f*sinf(p.z*3.84f)+.06f*(fbm(p*4,3)-.5f);
 return remap(.23f,0,fabsf(s-.567f))+.53f*remap(.144,0,fabsf(s+1.106f));
}
float channel(V p){
 float f=p.x+.17f*sinf(p.z*1.25f)+.54f;
 return remap(2.47,.247,abs(f));
}
void wornSlab(V p,V span,M m,bool step){
 V half=span*.5f;
 bool near=abs(p.x)<3.72f;
 int count=near?(step?104:48):19;
 float phase=R(0,122), tilt=R(-.021,.021), fault=R(-.394,.361);
 // Round the edges before cutting into the nosing and breaking a corner.
 float corner=R()<.5?-1:1;
 float snapped=R(.014,.184);
 float yaw=R(-.029,.029)*(step?.58f:1.f);
 auto vertex=[&](V t){
  V pos=half*t,world=p+pos;
  float bevel=step?.029f:.034f;
  V inner(clamp(pos.x,-half.x+bevel,half.x-bevel),clamp(pos.y,-half.y+bevel,half.y-bevel),
          clamp(pos.z,-half.z+bevel,half.z-bevel));
  float distance=half.z-pos.z;
  float edge=remap(.144,0,distance)*remap(-.01,.102,pos.y);
  float front=remap(.049,0,distance);
  float fraction=step?channel(world):.24f;
  float seam=remap(.065,.008,half.x-abs(pos.x));
  float strike=remap(snapped,0,half.x-pos.x*corner+distance*.73f);
  float shear=.024*noise(world*24)+.028*noise(world*8);
  float fissure=remap(.022,.001,abs(pos.x-fault*span.x+.154f*pos.z+shear));
  float scars=remap(.41,.71,fbm(world*9+phase,4));
  float weather=(.0028f*noise(world*35)+.011f*noise(world*6)-.007f);
  V r=inner+(pos-inner).unit()*min((pos-inner).len(),bevel);
  r.y+=tilt*t.x+weather+.009*sinf(phase+t.x*2.75);
  r.y-=edge*(.008f+.029f*fraction+.026f*rill(world)+.047f*scars+.018f*seam);
  r.y-=.013*fraction*sat(t.y)+.049*strike*sat(t.y)+fissure*.018f*sat(t.y);
  r.x-=corner*strike*.047f;
  r.z+=front*(weather*2.-.04*scars-.009*seam-.015*fissure-.05f*strike);
  r.x+=yaw*r.z;r.z-=yaw*r.x;
  return p+r;
 };
 auto axis=[](float f){return .48f*(2*f-1)-.52f*cosf(f*PI);};
 int high=near?16:6;
 quilt(count,near?31:11,m,[&](float a,float b){return vertex({axis(a),1,axis(b)});});
 for(int k:{-1,1}){
  quilt(count,high,m,[&](float a,float b){return vertex({axis(a),axis(b),float(k)});});
  quilt(near?31:11,high,m,[&](float a,float b){return vertex({float(k),axis(b),axis(a)});});
 }
}
void cobble(V p,float size,M m,int n){
 V u=disk(R(0,TAU)),v=u.cross(Y);
 float e=R(.53,.98),h=R(.36,.89),phase=R(1,85);
 quilt(n,n/2,m,[&](float a,float b){
  float f=TAU*a,t=(b-.5f)*PI;
  V s=(u*cosf(f)+v*sinf(f)*e)*cosf(t)+Y*(h*sinf(t));
  float grain=fbm(s*2.43f+phase,3);
  return p+s*(size*(.685f+.476f*grain)) + Y*(.059f*size*noise(s*7+phase));
 },true);
}
void land(){
 firstSmooth=sets[0].tri.size();
 for(int i=0;i<6;i++){
  float y=.161f+i*.154f,x=-5.42;
  while(x<5.42){
   float w=R(.72,1.76);
   wornSlab({x+w*.5f,y-.117f,-5.71f-i*.536f},{w-.012f,.239f,.54f},
      M(mix(rgb(0x887967),rgb(0xb2a894),R()),riser),true);
   x+=w;
  }
 }
 for(int j=-5;j<=12;j++){
  float z=j*.864f,x=-6.01;
  while(x<5.96){
   float w=R(.59,1.49),u=x+w*.5f;x+=w;
   float y=.068f+R(-.053,.037)+.047f*sinf(z*1.17+u)-.147f*remap(2.46,.95,abs(u-.61f*sinf(z*.92)+.49f));
   if(y<-.019&&R()<.85)continue;
   wornSlab({u,y-.114f,z},{w-.034f,.217f,.821f},M(0x887969,paving).scale(R(.61,1.28)),false);
  }
 }
 quilt(282,409,M(0x42301e,loam),[](float a,float b){
  V q(a*12-6,0,b*17.29f-5.49f);
  float away=abs(q.x+.54f-.41f*sinf(q.z*1.2f));
  float swell=remap(2.36,.41,(q-foot).len());
  float relief=fbm(q*2.4,4);
  float y=-.146f+.206f*remap(1.26,3.61,away+.37f*noise(q*2))+.121f*swell+.162f*(relief-.5f);
  return q+Y*y;
 });
 imprint(firstSmooth);
 size_t start=sets[0].tri.size();
 for(int j=0;j<1490;j++){
  V p(R(-5.44,5.44),0,R(-5.4,9.55));
  if(abs(p.x+.32)<1.41&&R()<.973)continue;
  float r=R(.022,.168)*R(.3,1.88);
  p.y=ground(p)-.135f*r;
  cobble(p,r,M(mix(rgb(0x554c40),rgb(0xa29985),R()),pebble),r>.081?18:10);
 }
 imprint(start);
}
