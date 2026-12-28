#pragma once
namespace kit {
const M kelp(0x246864,KPAINT),creamware(0xffefcf,KPAINT),thread(0x694634),dark(0x253332),accent(0xd56831,KPAINT);
// The same piece is on the neck or on the table. The carrying loop follows the lid.
void lid(V at,float yaw){
 auto s=pose(at,yaw,0);
 home::lathe({{.031,0},{.032,0},{.035,.002},{.035,.023},{.033,.027},{.028,.03},{0,.03},{0,.024},{.031,.024},{.031,0}},kelp,108);
 for(int i=0;i<64;i++){
  V p=turn(TAU*i/64)*.03498;
  pipe(p+Y*.006,p+Y*.021,.00061,kelp.scale(.75),6);
 }
 ring(Y*.025,X,Z,.034,.00056,ashWood,90);
 for(int i:{-1,1}){
  V q(i*.035,.017,0);
  pipe(q,q+X*(.004*i),.005,brass,24);
 }
 grid([](float u,float v){float angle=u*PI;return V(.038*cos(angle),.017+.053*sin(angle),.009*(v-.5));},kelp,90,8);
 for(int i:{-1,1})for(int j=0;j<40;j++){
  auto edge=[&](int k){return V(.038*cos(k*PI/40),.017+.053*sin(k*PI/40),.0045*i);};
  pipe(edge(j),edge(j+1),.0013,kelp,8);
 }
 F=s;
}
void flask(V at,float yaw,bool capped,V spare){
 auto f=pose(at,yaw,0);
 home::lathe({{0,0},{.031,0},{.035,.002},{.036,.005},{.036,.011},{.034,.017},{0,.018}},kelp,98);
 M powder(0xe29042,home::bind(home::Grain));
 home::lathe({{.035,.009},{.036,.012},{.036,.159},{.035,.167},{.031,.176},{.028,.18},{.028,.185},{.026,.185},{.026,.017},{0,.017}},powder,128);
 home::lathe({{.028,.181},{.031,.182},{.031,.186},{.029,.187},{.029,.204},{.027,.205},{.024,.204},{.024,.134},{0,.134}},steel,108);
 for(int i=0;i<4;i++)ring(Y*(.189+i*.0036),X,Z,.029,.001,steel,104);
 for(int j=0;j<3;j++)ring(Y*(.032+.0035*j),X,Z,.0359,.00054,creamware,104);
 ring({0,.125,.036},X,Y,.012,.0012,creamware,48);
 for(int i:{-1,1})stroke3({0,.119,.0362},{.006*i,.121,.037},{.006*i,.129,.0362},.0015,creamware,.0002);
 if(capped)lid(Y*.184,0);
 F=f;
 if(!capped)lid(spare,-.31);
}
// Local origin at centre of the base, footprint width by depth. Rounded rectangular moulding.
V contour(int step,float w,float d,float radius,float h){
 int j=step%64,q=j/16;float a=(q+(j%16)/15.f)*PI*.5f;
 return V((q==0||q==3?1:-1)*(w*.5-radius)+radius*cos(a),h,
          (q<2?1:-1)*(d*.5-radius)+radius*sin(a));
}
void tray(float w,float d,float y,float h,float r,M color,float taper=0){
 for(int j=0;j<64;j++){
  V a=contour(j,w-taper,d-taper,r,y),b=contour(j+1,w-taper,d-taper,r,y);
  V c=contour(j+1,w,d,r,y+h),e=contour(j,w,d,r,y+h);
  quad(a,b,c,e,color);tri(e,c,Y*(y+h),color);tri(a,b,Y*y,color);
  pipe(c,e,.0009,color,8);
 }
}
void cover(V at,float yaw,bool sealed){
 auto f=pose(at,yaw,0);
 tray(.206,.139,0,.009,.023,creamware);
 tray(.194,.127,.009,.003,.02,kelp);
 tray(.184,.117,.012,.0016,.017,kelp.scale(1.17));
 for(int k:{-1,1}){
  auto n=pose({0,.007,k*.069},k==1?0:PI,0);
  pipe({-.032,0,0},{.032,0,0},.0032,kelp,22);
  auto q=pose({},0,sealed?0:-1.57);
  slab({0,-.012,.003},.054,.028,.006,.005,kelp);
  for(int j=0;j<4;j++)box({0,-.021+.0023*j,.0062},{.038,.0007,.001},kelp.scale(.61));
  F=q;F=n;
 }
 ring({0,.014,0},X,Z,.012,.001,creamware,64);
 cylinder(Y*.014,.009,.003,accent);
 F=f;
}
void lunch(V at,float yaw,bool sealed,V spare){
 auto f=pose(at,yaw,0);
 tray(.201,.134,0,.009,.023,kelp,.008);
 tray(.202,.135,.008,.026,.023,creamware,.003);
 tray(.202,.135,.033,.006,.023,kelp);
 // Shallow upper tray, both inner wall and bottom remain visible when opened.
 for(int i=0;i<64;i++){
  auto b=[](int j,int k){
   float h[]={.038,.074,.074,.046};
   return contour(j,k<2?.2:.192,k<2?.135:.127,.023,h[k]);
  };
  for(int k=0;k<3;k++)
   quad(b(i,k),b(i+1,k),b(i+1,k+1),b(i,k+1),k==0?creamware:porcelain);
  tri(b(i,3),b(i+1,3),Y*.046,porcelain);
 }
 box({.025,.059,0},{.003,.026,.125},porcelain);
 if(sealed)cover(Y*.074,0,true);
 F=f;
 if(!sealed)cover(spare,-.36,false);
}
void gingham(V p,float yaw){
 auto f=pose(p,yaw,0);int slot=home::bind(home::Weave);
 auto pt=[](float x,float z){return V(.204*x,.006+.0024*sin(6*x-4*z)+.003*x*x*z*z,.134*z);};
 auto wrap=[](float t){return cosf(t*PI*11)>.05;};
 for(int j=-56;j<56;j++)for(int i=-84;i<84;i++){
  float x=i/84.f,z=j/56.f,u=(i+1)/84.f,v=(j+1)/56.f;
  int level=wrap(x)+wrap(z*.666);
  quad(pt(x,z),pt(u,z),pt(u,v),pt(x,v),M(level==2?0x993a25:level?0xdb8b67:0xfff0cd,slot));
 }
 for(int side:{-1,1})for(int i=0;i<80;i++){
  float a=i/40.f-1,b=(i+1)/40.f-1;
  for(int k=0;k<2;k++){
   auto rim=[&](float u){return k?pt(u,side):pt(side,u);};
   pipe(rim(a),rim(b),.0023,ivory,8);
   quad(rim(a),rim(b),rim(b)-Y*rim(b).y,rim(a)-Y*rim(a).y,clay);
  }
 }
 F=f;
}
}
