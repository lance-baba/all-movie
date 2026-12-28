namespace suv {
const M canvas(0x306666,29),piping(0x194340,28),twill(0xe6d4a7,29),strap(0x99542b,30),shellcoat(0xd5892e,17),welt(0x773e20,30);
void case20(V base,float yaw){
 auto f=pose(base,yaw,0);
 // 37 x 24 cm upright two-shell carry-on, including four recessed dual casters.
 for(int s:{-1,1})for(int b:{-1,1}){
  V q(.143*s,.024,b*.081);
  for(int j:{-1,1}){
   V k=q+X*(j*.008);
   pipe(k-X*.006,k+X*.006,.024,rubber,36);
   pipe(k-X*.0065,k+X*.0065,.015,iron,36);
   pipe(k-X*.007,k+X*.007,.0065,silver,16);
  }
  soft(q+Y*.022,{.015,.038,.021},.004,black);
  soft(q+Y*.033,{.052,.021,.048},.01,onyx);
 }
 for(int s:{-1,1}){
  soft({0,.301,.059*s},{.37,.489,.112},.041,shellcoat,11);
  for(int j=-4;j<=4;j++){
    float h=.391-.036*(j%2!=0)-.011*abs(j);
    soft({.034*j,.301,.114*s},{.016,h,.011},.005,shellcoat.scale(1.024),7);
  }
 }
 soft({0,.301,0},{.369,.487,.021},.01,welt,8);
 soft({0,.301,0},{.371,.49,.008},.0039,edge,8);
 for(int j:{-1,1}){
  soft({.061*j,.547,0},{.026,.012,.032},.005,welt);
  soft({.058*j,.546,-.063},{.032,.015,.041},.006,plastic);
  pipe({.058*j,.546,-.063},{.058*j,.559,-.063},.009,silver,16);
 }
 soft({0,.558,-.063},{.148,.024,.029},.011,black);
 form({{-.064,.546,0},{-.046,.563,0},{.046,.563,0},{.064,.546,0}},{.009,.015,.015,.009},welt,Z,.37,16,27);
 soft({.184,.409,0},{.006,.109,.037},.003,black);
 for(float y:{.383f,.398f,.413f})pipe({.187,y,0},{.191,y,0},.0053,silver,12);
 for(int s:{-1,1}){
  for(int j:{-1,1}){
   soft({s*.176,.301+.162*j,.04},{.02,.035,.026},.009,welt);
  }
 }
 // Blank luggage tag, leather cord through the top handle
 form({{.042,.56,-.009},{.065,.552,.062},{.073,.541,.101},{.078,.489,.124}}, {.002,.002,.002,.002},strap,X,1,10,28);
 auto tag=pose({.09,.444,.124},0,.027,.23);
 soft({},{.056,.097,.006},.003,strap);
 soft({0,-.006,.003},{.044,.067,.002},.001,iv);
 ring({0,.035,.003},X,Y,.0038,.0012,brass,19);
 for(int i=-1;i<=1;i++)box({-.004,.002+.008*i,.0045},{.025+.003*i,.001,.0005},welt);
 F=tag;F=f;
}
void strapLoop(float s){
 const vector<V> path={{-.111,.137,s*.168},{-.099,.188,s*.191},{-.058,.119,s*.202},{.007,.086,s*.205},{.084,.134,s*.195},{.106,.188,s*.18},{.113,.13,s*.169}};
 grid([&](float u,float t){
  V dir=(spline(path,t+.001f)-spline(path,t-.001f)).unit();
  return spline(path,t)+dir.cross(Z).unit()*((u-.5)*.021);},strap,5,56);
 for(float u:{-.01f,.01f})trace([&](float t){return spline(path,t)+(spline(path,t+.001f)-spline(path,t-.001f)).unit().cross(Z).unit()*u;},.0016,welt,60);
}
void tote(V base,float yaw,bool produce){
 auto f=pose(base,yaw,0);
 // Firm bottom and soft sidewalls. The two chambers have independent contents.
 soft({0,.009,0},{.461,.018,.322},.008,piping);
 for(int s:{-1,1}){
  soft({0,.094,s*.156},{.46,.174,.013},.006,canvas,7);
  soft({s*.221,.094,0},{.017,.174,.304},.008,canvas);
  soft({0,.18,s*.156},{.46,.009,.017},.004,piping);
  soft({s*.222,.18,0},{.019,.009,.307},.004,piping);
  for(int j:{-1,1}){
   soft({j*.111,.094,s*.164},{.029,.172,.004},.002,twill);
   soft({j*.111,.144,s*.167},{.025,.061,.005},.002,strap);
   pipe({j*.111,.133,s*.17},{j*.111,.133,s*.172},.0045,brass,14);
   soft({j*.224,.092,s*.155},{.013,.173,.017},.006,piping);
   for(int k=0;k<22;k++)box({j*.111+.009,.011+.005*k,s*.1665},{.0008,.0026,.0005},iv);
  }
  strapLoop(s);
 }
 soft({-.066,.091,0},{.012,.149,.307},.005,canvas);
 soft({-.145,.086,-.015},{.137,.137,.011},.005,canvas);
 soft({.07,.063,.165},{.072,.034,.004},.0017,twill);
 ring({.07,.063,.168},X,Y,.009,.0012,piping,28);
 if(!produce){
  kit::flask({-.146,.018,.065},.31,true,{});
  // Rolled plaid napkin and stacked lunch containers
  pipe({-.146,.018,-.084},{-.146,.224,-.084},.053,twill,64);
  for(int j=0;j<5;j++)ring({-.146,.224,-.084},X,Z,.0095*(j+1),.0025,j%2?iv:welt,52);
  for(int j=0;j<5;j++)ring({-.146,.182+.008*j,-.084},X,Z,.053,.00185,crimson,64);
  kit::lunch({.078,.018,.063},0,true,{});
  kit::lunch({.078,.106,.063},0,true,{});
  soft({.076,.072,-.081},{.255,.106,.123},.023,twill);
  for(int j=-1;j<=1;j++)home::mandarin({.074+.077*j,.157,-.073},.038,j+1);
 }else{
  for(int i:{-1,1}) {
   auto g=pose({-.143,.034,.068*i},0,i*.085,.108*(i+1));
   M bread(i<0?0xcb7524:0xe69b40,28);
   oval({0,.174,0},{.043,.181,.042},bread,52);
   for(int j=0;j<4;j++){
    auto r=pose({0,.207+j*.036,.042-j*.004},0,-.24,.451);
    oval({},{.027,.0067,.004},M(0xf6c57c,28),28);F=r;
   }
   F=g;
  }
  soft({.077,.064,.072},{.26,.092,.133},.023,twill);
  for(int j=0;j<3;j++)for(int q=0;q<2;q++)home::mandarin({-.002+j*.082,.144+.070*q,.071-.009*q},.04,j);
  for(int j=0;j<3;j++){
   auto g=pose({.08*j,.02,-.073},0,-.18,(1-j)*.12);
   oval(Y*.124,{.039,.126,.045},M(0xc9d587),44);
   for(int i=0;i<19;i++){
    auto r=pose({0,.088,0},i*2.399,0);
    float h=R(.142,.258),w=R(.023,.052),d=R(.036,.083);
    grid([&](float u,float v){
     float b=(u-.5)*2,ff=sinf(PI*powf(v,1.513));
     return V(b*(.006+w*ff),h*v+.019*v*sin(14*u+j*7)+.004*sin(v*21+b*3),d*(.31+v*v)+.017*abs(b)*ff+.005*sin(v*14+13*b));},M(i%2?0x78a538:0x4a8634,LEAF).scale(R(.7,1.28)),10,21);
    stroke3({0,0,.31*d},{0,h*.38,.27*d},{0,h*.92,d*1.07},.0035,0xb7cb6c,.0003,15);
    F=r;
   }
   F=g;
  }
 }
 F=f;
}
void cargo(int take){
 if(take==0||take==5)tote({.243,floorY,.245},-.058,false);
 if(take==0)case20({-.258,floorY,.235},.168);
 if(take==4)tote({-.219,floorY,.253},.033,true);
}
}
