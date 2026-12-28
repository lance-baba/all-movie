#pragma once
// Local table coordinates in metres. Sub-centimetre hollow slices with cut rims.
namespace garnish {
const M teal(0x13616c,KPAINT), persimmon(0xc94721,KPAINT), rice(0xfff0cb,KPAINT), 
 lime(0xd6f526,KPAINT), chalk(0xfffcf0,KPAINT), maple(0xb55825,WOOD);
float rng(int i){unsigned a=i+321123;a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;return float(a&65535)/65535.f;}
void onion(V p,int i,float spin=0,float flat=0){
 float r=.00295+.00128*rng(17*i),ratio=.78+.21*rng(i*21),h=.00136+.00108*rng(i*11+18);
 M c(i%8==0?0xb9dd66:i%5==0?0x79c532:i%3==1?0x096337:i%3==2?0x139d3d:0x167125);
 M rim=mix(c.c,rgb(0xc2ed86),.37+.28*rng(i+256));
 V u=disk(i*8.123),w=u.cross(Y);
 float a=(rng(i+112)*2.8-.8)*(1-flat)+spin;
 V n=Y*cosf(a)+w*sinf(a);w=u.cross(n)*ratio;
 float f=.42+.28*rng(19*i+321);
 V last=u*r;
 for(int j=1;j<=10;j++){
  float l=TAU*j/10;V next=(u*cosf(l)+w*sinf(l))*r;
  V top=p+n*h,bt=p-n*h;
  quad(top+last,top+next,bt+next,bt+last,c);
  quad(top+last*f,top+next*f,bt+next*f,bt+last*f,c.scale(.74));
  for(V pt:{top,bt})quad(pt+last,pt+next,pt+next*f,pt+last*f,rim);
  last=next;
 }
}
V bunch(int i){
 float rad=.0235*sqrtf((i%39+.6f)/39),ang=i*2.39996;
 return V(rad*cosf(ang),.0058*((i/39)-1.5)+.003*(rng(7*i)-.5),.85*rad*sinf(ang));
}
void frozen(V p,float roll){
 auto old=pose(p,.15,0,roll);
 oval({0,0,0},{.022,.010,.017},0x4a9d28,18,.08);
 for(int i=0;i<156;i++)onion(bunch(i),i);
 F=old;
}
float height(float x,float z){return .069f-2.9f*(x*x+z*z);}
void noodles(bool orange){
 seed=orange?697:574;
 M bowl=orange?persimmon:teal;
 home::lathe({{.0,.002},{.038,.002},{.039,0},{.043,0},{.044,.005},{.051,.009},{.066,.021},{.077,.035},{.086,.052},{.091,.069},{.09,.071},{.088,.07},{.083,.055},{.07,.03},{.035,.009},{0,.008}},bowl,112);
 home::lathe({{.088,.070},{.082,.053},{.069,.028},{.03,.01},{0,.009}},rice,112);
 ring(Y*.0704,X,Z,.0897,.0016,rice,96);
 ring(Y*.064,X,Z,.0898,.00075,rice,96);
 ring(Y*.009,X,Z,.051,.0009,rice,96);
 pipe(Y*.032,Y*.044,.075,0xa85713,80);
 oval({0,.043,0},{.077,.020,.077},0xbd7a26,44);
 for(int j=0;j<52;j++){
  float rad=R(.012,.033),ang=j*2.4,rad2=R(.013,.026);
  float offset=R(.015,.076-rad),wave=R(2.2,5.3),lo=R(-.004,0);
  V dir=disk(ang),center=dir*offset;
  auto coord=[&](float t){
   float k=t*TAU*1.33+ang;
   V p=center+dir*((rad+.003*sin(wave*k))*cos(k))+dir.cross(Y)*(rad2*sinf(k)+.004*cosf(3*k));
   return p+Y*(height(p.x,p.z)+lo+.002*sin(k*2.15+ang)-.008*powf(2*t-1,6));
  };
  M sauce=M(j%4?0xf3b850:0xdc862c).scale(R(.85,1.15));
  V prev=coord(0);
  for(int n=1;n<=59;n++){
   V next=coord(n/59.f);
   pipe(prev,next,.00225,sauce,7,.00225,false);prev=next;
  }
 }
 for(int j=0;j<92;j++){
  V p=disk(j*2.4)*R(.012,.074);
  p.y=height(p.x,p.z)+.002;
  auto f=pose(p,R(0,6),0,.22);
  if(j%4)oval({},{.00185,.00064,.00084},0xffe3a0,8);
  else box({},{.004,.002,.0035},0xae2816);
  F=f;
 }
 auto egg=pose({-.042,.064,-.031},.57,.27,.19);
 grid([&](float a,float b){
  float u=a*TAU;
  return disk(u)*V(.034,0,.03)*(b*(1+.054*cos(5*u)+.035*sin(u*9)))+Y*(.005*(1-b*b));
 },0xfff2ce,72,14);
 oval({.004,.005,.001},{.016,.011,.016},0xff8607,32);
 oval({-.001,.0146,.006},{.004,.001,.0017},0xffdf6a,12);
 F=egg;
 for(int j=0;j<11;j++){
  auto ff=pose({.034+R(-.01,.014),.063+.001*j,-.031+R(-.012,.011)},.32+R(-.4,.29),.16,R(-.4,.05));
  box({},{.005,.003,.047},M(j%4?0x7dab34:0x245c17));
  box({0,.0016,0},{.004,.0005,.047},0xafe663);
  F=ff;
 }
}
void sticks(V contact,float space,float lift){
 // The two tips close along the depth axis so they bracket the food.
 V d=V(.805,.58,-.18).unit();
 for(int s:{-1,1}){
  V a=contact+Z*(space*s);
  V b=contact+d*.242+Z*(.015*s);
  pipe(a,b,.00215,maple,16,.00465);
  pipe(mix(a,b,.72),b,.00422,0x452529,16,.0047);
  for(int j=0;j<2;j++)pipe(mix(a,b,.77+j*.037),mix(a,b,.776+j*.037),.00453,gilt,16);
 }
}
}
