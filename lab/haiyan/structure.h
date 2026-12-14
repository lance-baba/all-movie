void rail(V a,V b,float h=1.02,float pitch=1.51){
 int n=ceil((b-a).len()/pitch);
 for(int i=0;i<=n;i++){
  V p=mix(a,b,float(i)/n);
  pipe(p,p+Y*h,.027,creamcoat,8);pipe(p,p+Y*.145,.048,ink);
 }
 for(float y:{.34f,.65f,1.f})pipe(a+Y*y*h,b+Y*y*h,y>.9?.034:.019,y>.9?ink:creamcoat,10);
}
void life(V p,float r=.349){
 ring(p,X,Y,r,.067,red,48);
 ring(p,X,Y,r+.1,.012,walnut,48);
 for(int k=0;k<4;k++){
  float u=.66+k*PI*.5;V n(cosf(u),sinf(u),0);
  V a=p+n*r;pipe(a-n.cross(Z)*.068,a+n.cross(Z)*.068,.071,creamcoat,16);
  pipe(a+n*.066,a+n*.113,.009,walnut);
 }
}
void rubber(V p,float r){
 ring(p,X,Y,r,.117,seal,40);
 ring(p+Z*.106,X,Y,r,.011,tread,40);
 for(int s:{1,-1})rope(p+V(.35*s,.82,-.09),p+V(.16*s,r,-.006),Y*(-.079),.024,walnut);
}
// Each rivet crosses a real plate. Test actual fastener seats against the
// mesh after the scene is committed, so a moved cabin cannot silently pass.
struct Fixing{V position,axis;};
vector<Fixing> rivetSeats;
void fasten(V face){
 rivetSeats.push_back({F.pt(face),F.vec(Z)});
 pipe(face-Z*.017,face+Z*.013,.013,ink,8);
}
M navy(0x25434d,IRONPLATE), whitewash(0xd5d1b9,IRONPLATE),jadeSteel(0x446f66,IRONPLATE),oldSteel(0x494744,IRONPLATE),safety(0xda8223,IRONPLATE),tire(0x181b19,RUB);
const float seaY=-1.96;
V contour(int sign,float u,float y){
 // Rounded quarters and finer runs to the stem, underbody narrows to the keel.
 float z=-u*36, v=sat((u-.7f)/.30f), a=remap(.1,-2.86,y);
 float x=6.15-.71*sq(remap(.155,0,u))-2.87*v*v-.68*a*a-.13*v;
 float r=powf(sat(1-u/.069f),2);
 return V(sign*x,y,z-.35*a*r+.87*v*v*a);
}
V knuckle(int s,float u,float y){
 float t=u*PI*.5;
 V end=contour(s,0,y);
 return V(s*3.44,y,.57)+V(s*(abs(end.x)-3.44)*sinf(t),0,(end.z-.57)*(1-cosf(t)));
}
void ribs(V p,V q,float r,M mat){
 pipe(p,q,r,mat,12);
 V dir=(q-p).unit();int count=max(1,int((q-p).len()/1.12f));
 for(int i=0;i<=count;i++){
  V v=mix(p,q,(i+.5f)/(count+1));
  pipe(v-dir*.018,v+dir*.018,r+.014,oldSteel,12);
 }
}
void capstan(V p,float r){
 pipe(p,p+Y*(r*1.57),r,navy,24,r*.79);
 pipe(p+Y*(r*1.55),p+Y*(r*1.87),r*1.26,oldSteel,28);
 for(int i=0;i<4;i++)ring(p+Y*(.27+i*.24)*r,X,Z,.96*r,.127*r,walnut,28);
}
void shell(){
 box({0,-1.37,.422},{6.88,2.74,.295},navy);
 box({0,-.27,-17.71},{8.35,.539,35.77},navy);
 box({0,-.017,-17.71},{7.438,.034,35.9},tar);
 for(int s:{-1,1}){
  box({s*2.96,.002,-17.4},{.092,.003,35.005},golden);
  for(int k=0;k<5;k++){
   float y[]={-2.81,-1.68,-.558,-.262,.07,1.123};
   M m=k==0?red.scale(.48):k==2?ink:k==4?jadeSteel:navy;
   auto h=[&](float v,float u){return mix(y[k],y[k+1],v)+(k==4?.502f*v*sq(remap(.682,1,u)):0);};
   skin(112,8,m,[&](float u,float v){return contour(s,u,h(v,u));});
   skin(40,8,m,[&](float u,float v){return knuckle(s,u,h(v,0));});
   if(k==4){
    skin(112,1,navy,[&](float u,float v){return mix(contour(s,u,h(1,u)),contour(s,u,h(1,u))-X*(s*.25),v);});
    skin(40,1,navy,[&](float u,float v){return knuckle(s,u,h(1,0))-Z*(.227*v);});
    skin(112,1,oldSteel,[&](float u,float v){return mix(contour(s,u,0),V(s*3.47,0,-36*u),v);});
    skin(40,1,oldSteel,[&](float u,float v){return mix(knuckle(s,u,0),V(s*3.44,0,-2*u),v);});
    box({3.479*s,.527,.469},{.079,1.177,.249},navy);
   }
   if(k==2||k==4){
    float r=k==2?.108f:.058f;
    cord(124,r,tire,[&](float u){return contour(s,u,h(k==2?.54:1,u));});
    cord(41,r,tire,[&](float u){return knuckle(s,u,h(k==2?.54:1,0));});
   }
  }
  for(int k=0;k<8;k++){
   float z=-3.4-3.258*k+R(-.36,.36),u=-z/36;
   V p=contour(s,u,-.422+R(-.19,.12));
   Frame f=place(p+X*(s*.177),-Z*s,Y,X*s);
   float r=R(.348,.492);
   ring({},X,Y,r,.139,tire,48);ring(Z*.134,X,Y,r,.011,tread,42);
   for(int j:{-1,1}){
    V root(.37*j,1.057,-.216);
    pipe(root,root+Z*.18,.036,oldSteel);
    rope(root+Z*.17,{.163*j,r,.018},-Y*.1,.028,tire);
   }
   F=f;
  }
  for(int k=0;k<6;k++){
   V a=knuckle(s,.61,-.644+.165*k);
   V h=V(.85*s,0,-.43).unit();
   box3(a+Z*.026,h*(k%2?.137:.226),Y*.036,Z*.014,whitewash);
  }
  for(float u:{.371f,.898f}){
   V p=knuckle(s,u,.64),t=(knuckle(s,u+.003,.64)-p).unit(),n=t.cross(Y)*s;
   Frame f=place(p+n*.014,t,Y,n);
   box({0,0,.017},{.71,.263,.041},ink);
   for(int k:{-1,1})pipe({-.353,.13*k,.061},{.353,.13*k,.061},.036,oldSteel,14);
   for(int k:{-1,1})pipe({.33*k,-.13,.061},{.33*k,.13,.061},.037,oldSteel,14);
   F=f;
  }
  box({4.283*s,.566,-.083},{.72,1.132,.698},jadeSteel);
  capstan({4.283*s,1.132,-.083},.219);
  for(int k=0;k<7;k++){
   V p=contour(s,.173+.092*k,.391);
   pipe(p-X*.077*s,p+X*.079*s,.16,oldSteel,28);
   pipe(p+X*.079*s,p+X*.099*s,.119,tire,22);
  }
 }
 // Close the far end between the two shaped quarters.
 skin(24,18,navy,[&](float u,float v){
  float y=-2.81+v*2.81;
  return mix(contour(-1,1,y),contour(1,1,y),u);
 });
 // A ribbed steel ramp caught mid-lift; two hinge bearings and hydraulic arms.
 float angle=.47;
 V f=Z*cosf(angle)+Y*sinf(angle),n=Y*cosf(angle)-Z*sinf(angle),root(0,-.06,.573);
 Frame before=place(root,X,n,f);
 box({0,0,1.706},{6.829,.177,3.413},navy);
 for(int k=0;k<24;k++){
  float x=(k-11.5)*.279;
  box({x,-.166,1.706},{.068,.207,3.413},oldSteel);
  box({x,-.262,1.706},{.157,.037,3.413},navy);
 }
 for(int j=0;j<6;j++){
  float z=.037+j*.665;
  box({0,-.169,z},{6.88,.194,.058},navy);
  box({0,-.29,z},{6.88,.052,.18},oldSteel);
 }
 box({0,-.111,3.436},{6.891,.372,.11},golden);
 for(int j=-7;j<=7;j++)box3({j*.453,-.116,3.497},X*.207,X*.213+Y*.368,Z*.014,ink);
 for(int j=0;j<31;j++)box({0,.106,.058+j*.109},{6.78,.034,.038},metal);
 for(int s:{-1,1}){
  box({s*3.401,.085,1.698},{.114,.311,3.479},golden);
  for(int i=0;i<4;i++)pipe({s*3.463,-.187,.27+i*.84},{s*3.463,.086,.28+i*.84},.058,oldSteel);
 }
 F=before;
 for(int s:{-1,1}){
  pipe({s*3.04,-.102,.64},{s*3.89,-.102,.64},.148,oldSteel,26);
  V end=root+X*(s*3.397)+f*2.32;
  V p(s*3.719,3.751,-.411);
  pipe(p,mix(p,end,.541f),.099,golden,18);
  pipe(mix(p,end,.54f),end,.058,nick,18);
  pipe(end-X*.133,end+X*.133,.131,oldSteel,18);
 }
}
