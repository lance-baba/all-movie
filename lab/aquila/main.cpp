#include "model.h"
#include "light.h"
// Feather-local coordinates interpolated on the actual hit triangle.
struct UV {V a,b,c;};
vector<UV> atlas;
template<class P> void patch(int w,int h,M m,P surf){
 vector<V> prev(w+1),row(w+1);
 for(int j=0;j<=h;j++){
  float t=float(j)/h;if(m.k>=30&&m.k<=33)t=1-(1-t)*(1-t);
  for(int i=0;i<=w;i++){
   float u=2.f*i/w-1;
   row[i]=surf(u,t);
   if(i&&j){
    V c(u,t,0),b=c-Y*(m.k>=30&&m.k<=33?(2.f*(h-j)+1)/(h*h):1.f/h),d=c-X*2/w,a=d-Y/h;
    atlas.resize(sets[0].tri.size());
    tri(prev[i-1],prev[i],row[i],m);atlas.push_back({a,b,c});
    tri(prev[i-1],row[i],row[i-1],m);atlas.push_back({a,c,d});
   }
  }prev.swap(row);
 }
}
float bell(float u){return expf(-u*u);}
float ridge(float x){return 1.13f-.16f*bell((x-3)/1.55)+.46f*bell((x-5.85)/1.7)+.56f*bell(x/1.58);}
float foil(float x,float z,int s){
 return .25f+.12f*x-.23f*bell((x-3)/1.7)+.14f*z-.07f*z*z+(s>0?.01f:-.08f)*x;
}
void wing(int s){
 // Shoulder to wrist. Two sides join along a rounded leading edge.
 for(int face:{1,-1}){
 auto pt=[&](float x,float v,float lift){
  float z=ridge(x)-v;
  float h=(.35f-.026f*x)*sqrtf(sat(v*3))*sat(1-v/2.65f);
  return V(x*s,foil(x,z,s)+face*(h+lift),z);
 };
 patch(70,24,0x493527,[&](float u,float t){return pt(3.31f*(u+1),t*t*2.44,0);});
 for(int l=0;l<5;l++){
  int count=21+l*9;
  for(int i=0;i<count;i++){
   float x=.34+(i+R(-.22,.22))*6.4/count;
   float end=(2.52-.41*l)*(.99+.09*bell((x-5)/1.65))+R(-.19,.19);
   float w=5.65/count*R(.78,1.28),a=R(-.025,.025),skew=(x-2.6)*.14;
   V color=rgb(l<2?0x694b39:0x533e31)*R(.55,1.5);
   if(R()<.11)color=color*1.65;
   patch(8,15,M(color,31),[&](float u,float t){
    float q=t*end,xx=x+skew*t+u*w*sqrtf(sat(1-powf(t,5)));
    return pt(xx,q,.024f+l*.014f+a*t+.011f*(1-u*u)+t*.036f+u*.014f);
   });
  }
 }
 }
 // Broad overlapping secondaries; emargination confined to outer primaries.
 V tip[]={{6.32,0,-2.53},{6.74,0,-2.43},{7.23,0,-2.31},{7.8,0,-2.14},
 {8.47,0,-1.92},{9.12,0,-1.59},{9.89,0,-1.11},{10.37,0,-.46},{10.39,0,.19},{10.07,0,.83},{9.37,0,1.09},{8.44,0,1.23}};
 for(int i=-17;i<12;i++){
  float k=max(0,i)/11.f,x=i<0?6.f+i*.32f:5.74f+k*.62f;
  V start(x,0,ridge(x)-.61f+k*.25f);
  V end=i<0?V(6.32+i*.345f,0,-2.45f-.48f*bell((x-3.8)/2.5)+.26f*bell(x/1.9)):tip[i];
  end.z+=R(-.038,.038);float angle=k*1.57f;
  V across(cosf(angle),0,sinf(angle));
  float lift=R(-.045,.045)+.27*bell((k-.81)/.22);
  if(i>=0)for(int face:{1,-1})for(int l=0;l<3;l++){
   float e=R(.40,.54)-l*.116;
   patch(8,15,M(rgb(l==0?0x685145:0x644630)*R(.75,1.38),31),[&](float u,float t){
    float a=e*t,w=.29*sqrtf(1-powf(t,5))*min(1.f,.15f+3*a);
    V p=mix(start,end,a)+across*(w*u);
    return V(p.x*s,foil(p.x,p.z,s)+.036*u+lift*a*a+.16*max(0.f,p.x-7)*a+face*(.12+l*.044+.035*(1-u*u)),p.z);
   });
  }
  patch(12,32,M(rgb(i>=3?0x3d3736:0x554941)*R(.82,1.17),30),[&](float u,float t){
   float w=(1-.78*k*smooth(sat(1-t*2.2f)))*(i>=0?.51:.35)*sqrtf(sat(1-powf(t,i<3?15:5)));
   if(i>=5)w*=1-.56*smooth(sat((t-.46f)/.3f));
   V p=mix(start,end,t)+across*(w*u+.035*sin(PI*t)-.04*bell((k-1)/.09)*sin(PI*t));
   return V(p.x*s,foil(p.x,p.z,s)+.036*u*sqrtf(1-t*t)+.04*(1-u*u)*sqrtf(1-t*t)+lift*t*t+.16*max(0.f,p.x-7)*t,p.z);
  });
 }
}
void tailfan(){
 for(int i=0;i<12;i++){
  float a=(i-5.5)*.065f,r=R(3.64,3.73)-.27*powf((i-5.5)/5.5,2);
  patch(12,32,M(rgb(0x393335)*R(.8,1.2),32),[&](float u,float t){
   float w=.34*sqrtf(sat(1-powf(t,10)));
   return V(sinf(a)*(r*t+.84)+u*w,.05-.65*t+.036*u*sqrtf(1-t*t)-.24*a*a+.04*(1-u*u),-.99-r*t*cosf(a));
  });
 }
}
float girth(float z){return sqrtf(sat(1-powf(abs((z-.21)/2.86),2)))*(.56+.47*bell(z/1.58)+.20*bell((z-2.65)/.47));}
V trunk(float z,float a,float h){
 float r=girth(z)+h;
 return V(cosf(a)*r,.14*z+.98*r*sinf(a),z);
}
void bird(){
 tailfan();wing(1);wing(-1);
 patch(48,80,0x42312a,[](float u,float t){return trunk(-2.65+5.72*t,u*PI,0);});
 for(int j=0;j<31;j++)for(int i=0;i<42;i++){
  float z0=-1.8+j*.142+R(-.105,.105),a=TAU*(i+R(-.38,.38))/42;
  float length=R(.34,.73),da=R(.09,.19),sk=R(-.09,.09);
  float gold=sat((z0-1.35)*1.35)*sat(sinf(a)+.32)*R(.38,1.1);
  V c=mix(rgb(0x533b30),rgb(0x805635),gold)*R(.76,1.22);
  patch(6,11,M(c,33),[&](float u,float t){
   return trunk(z0-length*t,a+t*sk+u*da*sqrtf(1-t*t),.015+.043*t+.012*(1-u*u));
  });
 }
 for(int s:{1,-1}){
  oval({s*.36,-.66,-1.18},{.32,.33,.75},0x5a4031,18);
  for(int i=-1;i<2;i++){
   oval({s*.32+.095*i,-.83,-1.91},{.065,.093,.23},0x98713e);
   pipe({s*.32+.095*i,-.83,-2.07},{s*.32+.095*i,-.73,-2.22},.055,0x241e1b,10,.008);
  }
 }
 oval({0,.38,2.58},{.46,.454,.62},0x45362f,58);
 for(int j=0;j<22;j++)for(int i=0;i<72;i++){
  float u0=TAU*(i+R(-.42,.42))/72,phi=.14+j*.081+R(-.042,.042);
  float slope=R(-.09,.09),size=R(.46,1.08);
  V col=mix(rgb(0x45342b),rgb(0x91623a),sat((phi-.34)*1.12)*sat(sinf(u0)+.65))*R(.65,1.35);
  patch(4,6,M(col,33),[&](float u,float t){
   float q=phi+size*t,a=u0+t*slope+u*.095*sqrtf(1-t*t),r=(.46+.071*t+.013*(1-u*u))*sinf(q);
   return V(r*cosf(a),.38+r*sinf(a),2.58+.62*cosf(q));
  });
 }
 for(int s:{1,-1}){
  V p(s*.429,.468,2.844);
  oval(p,{.052,.096,.104},0x241b15,20);
  oval(p+X*(s*.028),{.042,.068,.071},0xa96c28,20);
  oval(p+X*(s*.05)+Z*.009,{.029,.052,.044},0x110f0e,18);
  oval(p+V(s*.073,.025,.022),.011,0xfafaff);
  for(int i=0;i<46;i++){
   float b=R(-.05,.22);
   patch(4,8,M(rgb(0x382e28)*R(.54,1.7),33),[&](float u,float t){
    float z=3.095-.64*t,f=(z-2.58)/.62;
    float y=.515+.21*t+b+.026*u;
    float x=.476*sqrtf(sat(1-f*f-powf((y-.38)/.478,2)))+.074*bell((t-.37)/.23)*bell(b/.064)+.009*(1-u*u);
    return V(s*x,y,z);
   });
  }
  pipe(p+V(-.034*s,-.17,.035),{s*.128,.308,3.39},.022,0xc19842,12,.015);
 }
 for(int s:{-1,1}){
  oval({s*.218,.399,3.153},{.012,.022,.04},0x362618);
  patch(4,32,0x292222,[&](float u,float t){
   return V(s*.231*sqrtf(1-t*t*t)*.97,.31+.009*u+.021*sin(t*3),2.95+.51*t);
  });
 }
 for(int j=0;j<32;j++){
  float t=j/32.f;
  V c=mix(rgb(0xb28432),rgb(0x737477),smooth(sat((t-.39)*5)));
  c=mix(c,rgb(0x302e30),smooth(sat((t-.6)*2.5)));
  patch(24,1,M(c,34),[&](float u,float v){
   float q=t+v/32,r=sqrtf(sat(1-q*q*q));
   return V(cosf(PI*u)*.23*r,.355+.158*r*sinf(PI*u)-.234*powf(q,8),2.952+.659*q-.073*powf(q,10));
  });
 }
}
V sampleBird(V o,V d,int mode,float u,float v){
 RTCRayHit hit{};hit.ray=ray(o,d);hit.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&hit);
 if(hit.hit.geomID==RTC_INVALID_GEOMETRY_ID){
  if(mode<2)return V(.82);
  if(d.y<-.32){
   float g=fb(2.5*u+11.45,v*3+19.4,4);
   float h=fb(u*7+34,v*9+71,3);
   V earth=mix(rgb(0x33404b),rgb(0x90805f),smooth(sat(g*2.1-.54)));
   return mix(earth,rgb(0xc9c8bc),sat(1.5*h+g*.61-.81)*.85+.043);
  }
  float f=fb(u*4,v*4,5);
  return mix(rgb(0x638ac2),rgb(0xf9f5eb),sat(f*1.42+v*.46-.16));
 }
 if(!mode)return V(.006);
 auto h=hit.hit;V n=V(h.Ng_x,h.Ng_y,h.Ng_z).unit();if(n.dot(d)>0)n=-n;
 V p=o+d*hit.ray.tfar;
 M m=sets[0].mat[h.primID];V c=m.c;
 if(m.k>=30){
  auto uv=atlas[h.primID];auto st=uv.a*(1-h.u-h.v)+uv.b*h.u+uv.c*h.v;
  float x=abs(st.x),t=st.y,b=t-.29*x;
  float fleck=fb(p.x*5+p.y*2,p.z*6,4);
  if(m.k==30&&abs(p.x)<7.6){
   float mottled=fb(p.x*3,p.z*2);
   c=mix(c,rgb(0x8b7766),sat((.76-t)*6)*sat((mottled-.22)*2)*sat((6.6-abs(p.x))*.95));
  }
  float tex=.65+.56*fleck+.48*N(x*3,b*135);
  if(m.k==32) c=mix(c,rgb(0x746253),sat((.74-t+.14*(fleck-.5))*18));
  if(m.k==30||m.k==32){
   tex*=.86+.135*sin(44*t+fleck*4+x*x*2);
   tex+=.85*bell(x/.027);
   tex+=.34*sat((x-.91)*14);
  }else{
   tex+=.45*sat((x-.81)*6)*sat((fleck-.43)*5);
   tex+=.31*sat((fleck-.58)*6);
  }
  if(m.k==31 || m.k==33){
   tex*=.39+1.04*fb(p.x*2.75+p.z,p.y*5+p.z*2);
   tex+=.33*sat((fleck-.52)*9)*sat((x-.48)*4);
  }
  c=c*tex;
 }
 if(mode==1)c=V(.41);
 V a=p+n*.001f,l=(sun+ball()*.064).unit();
 float ao=blocked(a,(n+ball()).unit(),1.65)?.14:1;
 V diffuse=V(.97,1.02,1.14)*((.62+.19*n.y)*ao+.09);
 if(l.dot(n)>0&&!blocked(a,l,32)) diffuse=diffuse+V(1,.85,.67)*(1.41*l.dot(n));
 V col=c*diffuse;
 if(m.k>=30)col=col+V(.038)*powf(1-abs(d.dot(n)),3)*ao;
 return col;
}
int main(int argc,char**argv){
 if(argc!=5)return 1;
 int view=atoi(argv[1]),mode=atoi(argv[2]),W=atoi(argv[3]),H=W*9/16,S=atoi(argv[4]);
 bird();
 // Roll into a glide: near hand flexes, far hand unloads and sweeps aft.
 for(auto &face:sets[0].tri)for(auto p:{&face.a,&face.b,&face.c}){
  float x=abs(p->x),b=smooth(sat((x-4.86)/5.68));
  p->z-=b*(p->x>0?1.46:.46);
  p->y+=b*(p->x>0?-.78:.42);
  if(x<.64&&p->z>2.21){
   float f=smooth(sat((p->z-2.21)/1.16));
   p->y+=.156*bell((p->z-2.64)/.39)*sat((.42-p->y)*2);
   p->x-=.073*f;p->y-=.057*f;
  }
 }
 commit();
 V dir[]={V(-.81,1,-.18),V(-1,-1,.9),V(-1,-.07,.1),V(.06,-.29,-1),V(-1,.08,.45),V(-.73,.72,.93)};
 V D=dir[view].unit(),A=D.cross(Y).unit(),B=A.cross(D);
 float angle[]={1.56,.88,0,0,0,-.57},f=angle[view];
 V U=A*cosf(f)+B*sinf(f),L=B*cosf(f)-A*sinf(f);
 float widths[]={20,21,14,23,2.8,20.6};
 V center=view==4?V(0,.33,2.5):view==2?V(0,.28,-.5):V(0,.41,-.35);
 sun=V(-.66,.59,.58).unit();
 vector<unsigned char> out(W*H*3);
 #pragma omp parallel for schedule(dynamic)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  seed=37+987651u*(i+W*j);
  V col;
  for(int k=0;k<S;k++){
   float u=(i+R())/W-.5,v=(j+R()-H*.5f)/W;
   V q=center+(U*u-L*v)*widths[view];
   col=col+sampleBird(q+D*45,-D,mode,u,v);
  }
  int idx=(i+W*j)*3;
  for(float x:{col.x,col.y,col.z})out[idx++]=255*sqrtf(sat(x/S));
 }
 fwrite(out.data(),1,out.size(),stdout);
}
