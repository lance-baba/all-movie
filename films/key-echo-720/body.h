const M knit(0xeee1c9,LINEN),jacket(0x345568,WOOL),welt(0x253d4d,WOOL),rib(0xb79877,LINEN);
float widthAt(float h,bool girl){
 static const vector<float> m={.173,.191,.197,.188,.19,.204,.219,.18,.058};
 static const vector<float> w={.155,.169,.153,.141,.155,.182,.18,.133,.051};
 return spline(girl?w:m,(h-.888)/.624);
}
V garmentPt(float a,float h,bool girl){
 float x=sin(a),z=cos(a),w=widthAt(h,girl);
 float wrinkles=.003*sin(16*a+h*11)*gauss((h-.996)/.116)+.002*cos(h*83+sin(a*6)*2.4)*gauss((h-1.13)/.23);
 float depth=w*(girl?.70:.736)+wrinkles;
 if(girl)depth+=.016*gauss((h-1.322)/.071)*max(0.f,z);
 return {w*x,h,z*depth+.022*sat((h-1.35)*6)};
}
V frontCloth(float x,float h,bool g){
 return garmentPt(asinf(clamp(x/widthAt(h,g),-.999f,.999f)),h,g);
}
void pocket(int s){
 // The jacket itself forms the back wall. The angled front lip opens with the wrist.
 float gape=s>0?span(10.94,11.39,11.93,12.22):0;
 auto cloth=[&](float u,float v){
  float x=.046+.131*u,h=.934+(.177-.133*u)*v;
  float opening=sin(u*PI);
  float puff=opening*(.012+.009*sin(v*PI)+.052*gape*powf(v,2));
  return frontCloth(s*x,h,false)+Z*(.0005+v*puff);
 };
 grid(cloth,jacket,48,38);
 auto trim=[&](float u,float v){
  return cloth(u,1-.016*v/(.177-.133*u))+Z*.002;
 };
 grid(trim,welt,60,6);
 for(int i=0;i<58;i++){
  float a=i/58.f,b=(i+1)/58.f;
  V p=trim(a,0),q=trim(b,0);
  pipe(p,q,.0024,jacket.scale(1.33),8);
  pipe(trim(a,.71)+Z*.0009,trim(a+.009,.71)+Z*.0009,.00046,0x97a49d,6);
  quad(p-Z*.001,q-Z*.001,q-Z*(.004+.055*gape*sin(b*PI))-Y*.012,p-Z*(.004+.055*gape*sin(a*PI))-Y*.012,0x17232e);
 }
}
void actor(int id){
 bool g=id==2;
 M m=g?knit:jacket;
 grid([&](float u,float v){return garmentPt(TAU*u,.888+.624*v,g);},m,144,120);
 grid([&](float u,float v){
  return garmentPt(TAU*u,.891+.046*v,g)+turn(TAU*u)*(.002+.001*cos(206*TAU*u));
 },g?M(0xdbcaaf,WOOL):welt,480,12);
 pipe(Y*1.46+Z*.031,Y*1.649+Z*.045,g?.042:.054,flesh,48);
 if(g){
  // Cable-knit panels follow the chest, with a ribbed collar.
  for(int i=-3;i<=3;i++)for(int j:{-1,1})for(int k=0;k<80;k++){
   auto curve=[&](float u){float h=.94+.5*u;return frontCloth(.037*i+.0052*j*sin(46*u),h,true)+Z*(.0017+.001*j*cos(46*u));};
   pipe(curve(k/80.f),curve((k+1)/80.f),.0022,M(0xe9d7b7,LINEN),7);
  }
  grid([](float u,float v){return V(0,1.471+.056*v,.024)+turn(u*TAU)*(.093-.035*v+.002*cos(84*TAU*u));},M(0xdac6a5,WOOL),336,16);
 }else{
  for(int s:{-1,1}){
   pocket(s);
   grid([&](float u,float v){return frontCloth(s*(.005+.008*u),.89+.571*v,false)+Z*.002;},welt,6,90);
  }
  for(int i=0;i<119;i++){
   float y=.894+i*.0047;
   box(frontCloth(0,y,false)+Z*.003,{.008,.002,.003},M(0x7f898c,METAL));
  }
  pipe({0,1.456,.026},{0,1.537,.037},.084,welt,64,.074);
  V clip=frontCloth(0,1.38,false)+Z*.009;
  box(clip,{.013,.022,.006},chrome);
  ring(clip-Y*.017+Z*.004,X,Y,.006,.0018,chrome);
 }
 player(id);
}
