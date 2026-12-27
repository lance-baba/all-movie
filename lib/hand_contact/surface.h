// Palm-space surface nets. Distances in mm. Coordinate frame from lib.hand_motion.
struct Track {V x,y,z,wrist,p[5][4],center,normal,elbow,shoulder;float drive[6];};
namespace hm {
struct Solid {
 V c,n;float r,h;
 Solid(const Track &t,int shot):c(t.center),n(t.normal),r(shot==0?35:shot==1?38:32),h(shot==0?3.5f:shot==1?56.f:0){}
 float gap(V p,V &out)const{
  V d=p-c;if(!h){out=d.unit();return d.len()-r;}
  float z=d.dot(n);
  V axis=n*(z>0?1.f:-1.f),flat=d-n*z;
  float a=flat.len()-r,b=fabsf(z)-h;
  out=flat.unit();
  if(a>0&&b>0){out=(out*a+axis*b).unit();return sqrtf(a*a+b*b);}
  if(b>a){out=axis;return b;}
  return a;
 }
};
// Blend two tissue fields with a finite width at the joint.
float unite(float a,float b,float width){
 float k=max(0.f,width-fabsf(a-b));
 return min(a,b)-k*k*(.25f/width);
}
struct Field {
 const Track& t;Solid prop;
 V low;float step;int nx,ny,nz,plane;
 vector<float> d;
 vector<int> ids;
 vector<V> pts;
 vector<M> dyes;
 float worst=1000,adjust=0,floor=1000,at[5]={100,100,100,100,100};
 V p[5][4],e;
 V dir(V a){return {a.dot(t.x),a.dot(t.y),a.dot(t.z)};}
 V world(V a){return t.wrist+t.x*a.x+t.y*a.y+t.z*a.z;}
 Field(const Track& track,int shot,float spacing):t(track),prop(track,shot),step(spacing){
  low=V(-60,-60,-75);
  V high(58,65,100);
  e=dir((t.elbow-t.wrist).unit());
  for(int i=0;i<5;i++)for(int j=0;j<4;j++){
   V a=p[i][j]=dir(t.p[i][j]-t.wrist);
   for(auto k:{&V::x,&V::y,&V::z}){
    low.*k=min(low.*k,floorf((a.*k-24)/step)*step);
    high.*k=max(high.*k,a.*k+24);
   }
  }
  // Integer lattice origin keeps the sampling stable during translation.
  low=V(floorf(low.x/step),floorf(low.y/step),floorf(low.z/step))*step;
  nx=ceilf((high.x-low.x)/step)+2;ny=ceilf((high.y-low.y)/step)+2;nz=ceilf((high.z-low.z)/step)+2;
  plane=nx*ny;d.assign(plane*nz,1000);ids.assign(plane*nz,-1);
 }
 template<class Fn>void stamp(V a,V extent,float blend,Fn fn){
  V lo=(a-extent-low)/step,hi=(a+extent-low)/step;
  for(int z=max(0,int(lo.z));z<min(nz,int(hi.z)+2);z++)
   for(int y=max(0,int(lo.y));y<min(ny,int(hi.y)+2);y++)
    for(int x=max(0,int(lo.x));x<min(nx,int(hi.x)+2);x++){
     int i=x+y*nx+z*plane;
     float sd=fn(low+V(x,y,z)*step);
     d[i]=unite(d[i],sd,blend);
    }
 }
 void ovalField(V a,V r,float blend){
  float k=min({r.x,r.y,r.z});
  V inv(1/r.x,1/r.y,1/r.z);
  stamp(a,r+V(blend+6),blend,[=](V x){return (((x-a)*inv).len()-1)*k;});
 }
 void link(V a,V b,float r,float s,float blend,float depth=1){
  V v=b-a;float iv=1/v.dot(v);
  stamp((a+b)*.5f,V(max(r,s)+blend+v.len()*.5f+4),blend,[=](V x){
   float u=sat((x-a).dot(v)*iv);
   V dif=x-a-v*u;dif.y/=depth;
   return dif.len()-mix(r,s,u);
  });
 }
 void anatomy(){
  // Carpal arch, thumb pad, hypothenar pad, transverse metacarpal arch.
  link(e*36,V(0,-1,9),26,27,4,.71);
  link({0,-1,9},{0,-2,61},27,36,6,.49);
  ovalField({0,-4,60},{39,14,29},7);
  ovalField({21,3,45},{14,13,33},8);
  V a=p[0][0],b=p[0][1];
  V base=mix(a,b,.49f)+V(2,-5,8);
  link({-9,4,12},base,16.5,17,10,.94);
  link(base,b,15.8,12.6,8);
  link({-22,3,47},mix(base,b,.40f),14,10,8);
  // Four slightly separated metacarpals. Keep the distal fingers independent.
  for(int i=1;i<5;i++){
   V a=p[i][0];
   link({a.x*.67f,-1,41},a,13.4f,i==4?9.1f:10.1f,6);
   link(a,p[i][1],i==4?8.5f:9.95f,i==4?7.f:i==3?8.f:9.f,2.5);
  }
  const float r[][4]={{15,12,10,9},{10,9,8,7.5},{10,9,8,7.5},{9,8,7.5,7},{8.5,7,6,6}};
  for(int i=0;i<5;i++){
   for(int j=1;j<3;j++){
    V a=p[i][j],b=p[i][j+1];
    float tip=r[i][j+1]+(j==2?.42f*t.drive[i]:0);
    link(a,b,r[i][j]-.16f,tip,1.5f);
   }
  }
 }
 V fit(V a,M& dye){
  V pos=world(a),n;float sd=prop.gap(pos,n);
  float warmth=0,crease=0,drive=0;
  int finger=-1;float near=1e6;
  for(int i=0;i<5;i++){
   V v=a-p[i][3];float dd=v.dot(v);
   if(dd<near){near=dd;finger=i;}
   if(dd<400){
    warmth=max(warmth,.15f*sat(1-dd/400));
    drive=max(drive,t.drive[i]*sat((400-dd)/200));
   }
   for(int j=1;j<3;j++){
    V x=a-p[i][j];
    if(x.dot(x)>154)continue;
    V d0=(p[i][j]-p[i][j-1]).unit(),d1=(p[i][j+1]-p[i][j]).unit();
    float u=x.dot((d0+d1).unit());
    crease=max(crease,sat(.8f-fabsf(u))*.17f*sat((d1-d0).len()));
   }
  }
  // Flatten the pad near contact and preserve a soft, rounded shoulder around it.
  if(sd<4 && drive>.01f){
   V v=pos-t.p[finger][3];V tangent=v-n*v.dot(n);
   pos=pos+tangent*(.045f*drive*sat((4-sd)/3));
   pos=pos-n*(drive*sat(1.f-max(0.f,sd)*.28f));
   sd=prop.gap(pos,n);
  }
  if(sd<.025f){
   adjust=max(adjust,-sd);pos=pos+n*(.025f-sd);
   warmth+=.16f*drive;
  }
  float dist=prop.gap(pos,n);
  if(near<222)at[finger]=min(at[finger],dist);
  worst=min(worst,dist);floor=min(floor,pos.y);
  if(a.y>6 && a.z>10 && a.z<81){
   float s=sat((a.y-6)/6);
   float line=a.z-64+.17*a.x+.004f*a.x*a.x;
   float arc=a.x+1.f+.017f*(a.z-25)*(a.z-25);
   crease+=s*(.125f*gauss(line/1.45f)*sat((a.x+21)/23)
            +.11f*gauss(arc/1.8f)*sat((55-a.z)/18));
  }
  V shade=mix(flesh.c,rgb(0xe37762),warmth+.055f*sat(a.y/15));
  dye=M(shade*(1-crease),SKIN);return pos;
 }
 void emit(){
  int offsets[8]={0,1,nx,1+nx,plane,plane+1,plane+nx,plane+nx+1};
  auto face=[&](int k,int a,int b){
   int v=ids[k],w=ids[k-a],x=ids[k-a-b],y=ids[k-b];
   if(min({v,w,x,y})<0)return;
   M mat((dyes[v].c+dyes[w].c+dyes[x].c+dyes[y].c)*.25,SKIN);
   quad(pts[v],pts[w],pts[x],pts[y],mat);
  };
  for(int z=0;z<nz-1;z++)for(int y=0;y<ny-1;y++)for(int x=0;x<nx-1;x++){
   int i=x+nx*y+plane*z;
   if(fabsf(d[i])>step*3)continue;
   int mask=0;
   for(int j=0;j<8;j++)mask|=int(d[i+offsets[j]]<0)<<j;
   if(!mask||mask==255)continue;
   V center;int count=0;
   for(int j=0;j<7;j++)for(int k:{1,2,4}){
    if((j&k)||!(((mask>>j)^(mask>>(j+k)))&1))continue;
    float a=d[i+offsets[j]],b=d[i+offsets[j+k]];
    center=center+V(j&1,(j>>1)&1,(j>>2)&1)+(k==1?X:k==2?Y:Z)*(a/(a-b));count++;
   }
   V local=low+(V(x,y,z)+center/count)*step;
   M tint;ids[i]=int(pts.size());pts.push_back(fit(local,tint));dyes.push_back(tint);
   if(x&&y&&z){
    if(((mask>>1)^mask)&1)face(i,nx,plane);
    if(((mask>>2)^mask)&1)face(i,plane,1);
    if(((mask>>4)^mask)&1)face(i,1,nx);
   }
  }
 }
};
void sleeve(const Track& t){
 V a=t.shoulder,b=t.elbow,c=t.wrist,u=(a-b).unit(),v=(b-c).unit();
 form({a,a-u*84,b+u*90,b+u*47,b+u*17,b-v*13,b-v*44,b-v*99,c+v*102,c+v*63,c+v*43},
      {61,57,51,53,54,54,52,50,43,41,37},knit,t.y,.935,60,88,4.6);
 form({c+v*59,c+v*53,c+v*43,c+v*28,c+v*17,c+v*14},
      {38,39,36,34,33,30},band,t.x,.8,52,25,.5);
 V x=(t.x-v*v.dot(t.x)).unit(),y=v.cross(x);
 for(int j=0;j<42;j++){
  float h=j*TAU/42;
  V l=x*cosf(h)+y*(.8f*sinf(h));
  form({c+v*51+l*38,c+v*37+l*35,c+v*18+l*32.6f},
       {.65f,.81f,.65f},M(0x235363,WOOL),x,1,6,6);
 }
}
void nails(const Track &t,const Solid &solid){
 for(int i=0;i<5;i++){
  auto p=t.p[i];
  float r=i==0?9.f:i==4?6.f:i==3?7.f:7.5f;
  V forward=(p[3]-p[2]).unit(),outward=i? t.x.cross(forward):t.y-t.x*.52f;
  V surface;
  float gap=solid.gap(p[3],surface);
  if(!i)outward=mix(outward.unit(),surface,smooth(sat((21-gap)/10))*.73f);
  V back=(outward-forward*forward.dot(outward)).unit();
  V lateral=back.cross(forward);
  // Curved nail plate and a narrow free edge, clipped against the held object.
  auto point=[&](float u,float v){
   float a=.71f*(2*u-1),b=1.49f*v-1.05f;
   float taper=1-.15f*powf(2*v-1,4);
   a*=taper;
   float h=sqrtf(max(.01f,1.f-a*a-max(b,0.f)*max(b,0.f)))+.077f-.04f*powf(2*v-1,4);
   h+=t.drive[i]*.42f/r;
   V q=p[3]+(forward*b+back*h+lateral*a)*r,n;
   float sd=solid.gap(q,n);
   return q+n*max(0.f,.05f-sd);
  };
  for(int j=0;j<12;j++)for(int k=0;k<12;k++){
   float a=j/12.f,b=k/12.f,d=1.f/12.f;
   quad(point(a,b),point(a+d,b),point(a+d,b+d),point(a,b+d),
        k>=11?M(0xffdec2,SKIN):nail);
  }
 }
}
}
void model(const Track& t){
 hm::Field f(t,frame%288/96,frame<288?1.58f:2.1f);
 f.anatomy();f.emit();hm::sleeve(t);hm::nails(t,f.prop);
 fprintf(stderr,"SKIN %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n",frame,f.worst,f.adjust,f.floor,
         f.at[0],f.at[1],f.at[2],f.at[3],f.at[4]);
}
