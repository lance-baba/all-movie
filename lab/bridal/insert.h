// Tailored insert for the hand / adhesive / wool contact. Dimensions in metres.
void insertionHand(){
 // Left hand curves around the grip. The palm stays on the far side.
 V c(.191,-.02,.054);
 V wrist=c+V(.059,.003,-.014);
 V elbow=wrist+V(.086,-.031,-.174);
 pipe(wrist+V(.041,.003,-.005),elbow,.052,suit,44,.072);
 oval(elbow,.072,suit,36);
 pipe(wrist,wrist+V(.04,.004,-.01),.036,ivory,42,.046);
 oval(c+V(.014,0,-.024),{.065,.05,.023},skin,48);
 for(int i=0;i<4;i++){
  V p=c+X*(.031-.021*i);
  float h=.028-(i==0?.005:0);
  V a=p+V(0,-h,-.022),b=p+V(-.003,-h,.012),e=p+V(-.009,.001,.03);
  pipe(a,b,.012,skin,28,.011);oval(b,.011,skin,24);
  pipe(b,e,.011,skin,32,.009);oval(e,.009,skin,24);
  oval(e+V(0,-.003,.008),{.006,.007,.0026},0xf7b995,24);
 }
 V a=c+V(.029,.03,-.02),b=c+V(-.016,.037,.018),e=c+V(-.047,.02,.022);
 pipe(a,b,.019,skin,36,.015);oval(b,.015,skin,32);
 pipe(b,e,.015,skin,36,.013);oval(e,.013,skin,32);
 oval(e+V(.005,0,.011),{.01,.008,.003},0xffbd9d,32);
}
void insertShot(){
 auto old=place({-.06,0,.14});
 portraitHead();
 pipe(Y*1.25,Y*1.52,.092,skin,36);
 oval({0,1.26,0},{.238,.107,.212},suit,48);
 pipe(Y*1.296,Y*1.402,.13,ivory,48);
 pipe(Y*.523,Y*.777,.195,suit,48);
 // Curved jacket panels flatten across the contact strip.
 auto height=[](float x,float y){
   float u=max(0.f,abs(x)-.129f);
   return .219-.006f*powf((y-1.105f)*3,2)-u*u*4.32f+.052f*u*cosf(142*y+25*x);};
 auto pt=[&](float x,float y){return V(x,y,height(x,y));};
 for(int i=0;i<100;i++)for(int j=0;j<102;j++){
  float x=(i-50)*.005,y=.714+j*.006;
  quad(pt(x,y),pt(x+.005,y),pt(x+.005,y+.006),pt(x,y+.006),suit);
 }
 for(float s:{-1.f,1.f}){
  pipe({s*.275,.831,.021},{s*.232,1.257,.007},.08,suit,54,.093);
  oval({s*.221,1.261,.027},{.093,.093,.107},suit,48);
  V a(0,1.142,.222),b(s*.112,1.358,.223),c(s*.178,1.282,.215),d(s*.127,1.243,.225);
  quad(a,b,c,d,lapel);
  tri(a,b,Y*1.366+Z*.225,ivory);
  pipe(a,d,.0017,lapel,12);
  for(int j=0;j<32;j++){
   auto seam=[&](float u){return mix(a,d,u/32)+V(-.005*s,.006,.001);};
   pipe(seam(j),seam(j+.61),.00038,0x808391,6);
  }
  pipe({0,1.319,.235},{s*.078,1.335,.239},.022,ruby,28,.046);
 }
 oval({0,1.32,.239},.025,ruby,32);
 pipe({-.145,1.192,.227},{-.181,1.268,.228},.004,0x59682c,14);
 auto bouquet=place({-.176,1.255,.24},X,Z,-Y);
 rose({},.85,ruby);F=bouquet;
 // Tailor's breast pocket on the other side.
 for(int i=0;i<32;i++){
  float x=.104+.0036*i;
  auto lip=[&](float a,float v){return pt(a,1.149+.123*a+v)+Z*.003;};
  quad(lip(x,0),lip(x+.0036,0),lip(x+.0036,.012),lip(x,.012),lapel);
 }
 pipe(pt(0,.718),pt(0,1.072),.0016,lapel,10);
 for(int k=0;k<2;k++){
  V p=pt(0,.958-k*.121);
  pipe(p,p+Z*.004,.012,iron,56);ring(p+Z*.004,X,Y,.01,.0006,brass,48);
  for(int i:{-1,1})pipe(p+V(.002*i,-.002,.004),p+V(.002*i,.002,.004),.00064,suit,6);
 }
 // Same prop as on the cabinet. A small diagonal lies along the jacket.
 V origin(-.037,1.076,.219+radius-.00026);
 V axis=V(1,-.237,0).unit(),up=Z.cross(axis);
 for(int i=0;i<89;i++){
  float x=R(-.172,.14),y=R(.933,1.192);
  V p(x,y,0);
  if(abs((p-origin).dot(axis))<width*.51 && (p-origin).dot(up)<.002)continue;
  if(y>1.144-abs(x)*.06)continue;
  float a=R(-1,2.2),length=R(.012,.039),bend=R(-.005,.005);
  auto hair=[&](float k){
   float v=k/9;
   V q=p+V(sin(a),cos(a),0)*((v-.5)*length)+V(-cos(a),sin(a),0)*(4*v*(1-v)*bend);
   return pt(q.x,q.y)+Z*(.0004+.00052*sin(v*PI));};
  for(int j=0;j<9;j++)pipe(hair(j),hair(j+1),.00039,pelt,6,.00039,false);
 }
 auto drum=place(origin,axis,up,Z);
 roller();
 for(int i=0;i<27;i++){
  float x=R(-.05,.05),a=R(-.92,1.39),v=R(-.035,.035),u=R(.22,.59);
  auto strand=[&](float s){
   float t=s/14.f-.5,ang=a+t*u;
   return X*(x+t*v+.0036*sin(5*t))+(Z*cosf(ang)+Y*sinf(ang))*(radius+.00045);};
  for(int j=0;j<14;j++)pipe(strand(j),strand(j+1),.00031,0xc7bca2,6,.00031,false);
 }
 insertionHand();
 F=drum;F=old;
 eye={-.298,1.155,.946};target={-.037,1.111,.392};fov=53;
}
