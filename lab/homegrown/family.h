// Respect the series' inlaid eyes. Softer cheeks and lower lids, temples,
// swept silver strands, separate bun and wire spectacles.
namespace granny {
using kids::lockOfHair;
float faceZ(float x,float y){
 return .093-1.61*(y+.01)*(y+.01)-3.37*x*x+.014*gauss(x/.008)*gauss((y+.031)/.016)
 +.004*gauss((abs(x)-.043)/.019)*gauss((y+.024)/.017);
}
V front(float x,float y,float r=.001){return {x,y,faceZ(x,y)+r};}
const M flesh(0xecad88,SKIN),line(0x483038),blouse(0x863b42,LINEN),cuff(0x532935,LINEN),denim(0x265658,WOOL),slacks(0x363041,WOOL),edge(0xfbc886,LINEN);
void face(){
 float puzzled=.03,open=.61,smile=.88,gaze=.0055,look=.91,nod=0,hug=0,speech=.24;
 bool mom=false,small=true;
 vector<float> widths={.005,(small?.047:.043),.068,(small?.078:.074),.088,.088,.086,.081,.065,.042,.001};
 grid([&](float a,float b){
  float u=a*TAU,y=-.108+.247*b,x=spline(widths,b)*sinf(u);
  float z=faceZ(x,y);
  float side=sqrtf(max(0.f,cosf(u)));
  if(cosf(u)>=0)z=mix(-.003f+.059f*gauss(b/.2),z,1-powf(1-side,3));
  else z=-.003+.059f*gauss(b/.2)+.106*cosf(u)*sinf(PI*pow(b,.75f));
  return V(x,y,z);
 },flesh,112,64);
 for(int s:{-1,1}){
  oval({s*.081,-.019,.002},{.016,.028,.013},flesh,28);
  oval({s*.085,-.019,.012},{.008,.017,.004},0xd78877,24);
  auto lid=[&](float u,float v,float r=0){
   float p=2*u-1,y=.002+.003*p, h=sqrtf(max(.0f,1-p*p));
   y+=h*mix(-.004f,.001f+open*(.021f*v-.010f),sat(open*5));
   return front(s*(.036+p*.019),y,.0016+r);
  };
  grid([&](float u,float v){return lid(u,v);},0xfff7eb,40,8);
  float cx=.035*s+gaze,cy=.002-.002*(look+hug)-.002*nod;
  for(int i=0;i<144;i++)for(int j=0;j<80;j++){
   float u=(i+.5f)/144,v=(j+.5f)/80;
   V q=lid(u,v);
   float dx=q.x-cx,dy=q.y-cy,d=sqrtf(dx*dx+.78f*dy*dy);
   if(d>.0108f)continue;
   int col=d>.0091||d<.0049?0x1a131e:dy>.001?0x412432:dy>-.004?0x895038:0xe99e46;
   if(hypotf(dx+.003,dy-.004)<.0024||hypotf(dx-.004,dy+.004)<.001)col=0xffffff;
   auto cell=[&](int a,int b){return lid(a/144.f,b/80.f,.00045);};
   quad(cell(i,j),cell(i+1,j),cell(i+1,j+1),cell(i,j+1),M(col,col==0xffffff?LIGHT:PLAIN));
  }
  for(int i=0;i<28;i++){
   float u=i/28.f,v=(i+1)/28.f;
   auto edge=[&](float k){return lid(k,1,.001);};
   pipe(edge(u),edge(v),.0006+.00125*sin(u*2.54),line,7,.0006+.00125*sin(v*2.54),false);
   if(i>10&&open>.14)pipe(lid(u,0,.001),lid(v,0,.001),.00042,0x6a3840,6);
   auto brow=[&](float k){return front(s*(.012+.045*k),.020+.006*sinf(2.73*k)+.009*puzzled*(s>0?1:-.19)-.005*k+.004*smile,.002);};
   pipe(brow(u),brow(v),.0029*(1-.86*u),M(0x624c45),8);
  }
  V edge=lid(1,1,.001);
  stroke3(edge,edge+V(.004*s,.002,0),edge+V(.006*s,.005,-.001),.00134,line);
  for(int i=0;i<3;i++){
   float x=s*(.042+.004*i);
   pipe(front(x,-.019),front(x+.002,-.014),.00044,0xe99288);
  }
 }
 stroke3(front(.002,-.026),front(-.005,-.034,.002),front(.001,-.034,.002),.00084,0x984f49);
 float mouth=speech*(mom?.013f:.018f);
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.055+x*x*(.008*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mom)for(int j=0;j<30;j++)pipe(lip(j/30.f,.92),lip((j+1)/30.f,.92),.00145,0xbd6460,8);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
 M pewter(0x594849,METAL),silk(0x8b807c),silver(0xbbb2a8);
 for(int s:{1,-1}){
  V c(s*.036,-.005,.112);
  ring(c,X,Y,.029,.00168,pewter,64);
  pipe(c+X*(s*.029),{s*.087,.001,.006},.0018,pewter);
  oval({s*.084,-.039,.021},.0054,ivory,18);
  for(float f:{-.006f,.001f,.008f})stroke3(front(.057*s,-.004+f),front(.061*s,-.005+f*1.3),front(.068*s,-.005+f*1.55),.00067,0xa66551);
  stroke3(front(.023*s,-.042),front(.032*s,-.048),front(.032*s,-.062),.00078,0xb46150);
  stroke3(front(.03*s,-.012),front(.039*s,-.018),front(.052*s,-.012),.0007,0xbc725d);
 }
 pipe({-.009,.001,.112},{.009,.001,.112},.0018,pewter);
 // Swept silver cap with coherent hairline, fine combed highlights and wisps.
 oval({0,.077,-.159},{.072,.07,.064},0x635958,56);
 for(int i=0;i<11;i++)ring({0,.077,-.144-i*.0063},X,Y,.068-.00024*i*i,.00153,silk,52);
 auto cap=[](float u,float v){
  float a=u*TAU;
  float hem=.012+.043*cosf(a)+.016*gauss(sinf(a+.265)*3)-.034*gauss((cosf(a)-.525)*5);
  float h=asinf((hem-.046)/.13);
  float t=h+(PI*.5f-h)*v;
  float z=cosf(a),x=sinf(a);
  float r=cosf(t)*(1+.048*sin(PI*v)+.015*sin(9*a+4*v));
  return V(.105*x*r,.046+.13*sin(t),-.009+.127*z*r);
 };
 grid(cap,M(0x5c5252),146,63);
 for(int s:{-1,1})for(int j=0;j<61;j++){
   float t=j/60.f;
   M col=j%6==0?M(0x8e8581):j%4?M(0x706769):M(0x635854);
   auto curve=[&](float f){
    float a=-.265f+s*(f*3.14);
    float v=.008+.99*t*(1-.33*f)+.14*f+(.051+.022*s)*sin(2*PI*f);
    V c=cap(a/TAU,v);
    return c+(c-Y*.046).unit()*(.0009+.0007*sin(11*t));
   };
   suv::trace(curve,j%7==0?.0018:.00132,col,42,6);
  }
 for(int s:{1,-1}){
  for(int j=0;j<4;j++)lockOfHair({s*.063,.077,.053},{s*.103,.024,.044},{s*(.081+.002*j),-.029+.004*j,.039},.009,j%2?0xa39180:0x827574);
 }

}
void actor(V p){
 Frame root=pose(p,.205,.0);
 for(int s:{-1,1}){
  float x=s*.094,z=s*.051;
  form({{x,.082,z},{x,.398,z+.03},{s*.083,.796,0}},{.07,.081,.1},slacks,X,1.1,22,30,.004);
  Frame a=pose({x,0,z},s*.141,0);
  soft({0,.017,.027},{.114,.034,.224},.015,ivory);
  oval({0,.056,.026},{.057,.046,.107},ink,32);
  oval({0,.084,.071},{.035,.009,.011},cuff,24);
  F=a;
 }
 pipe({0,1.26,.034},{0,1.429,.073},.058,flesh,30);
 form({{0,.68,0},{0,.77,0},{0,.914,0},{0,1.124,.022},{0,1.268,.034},{0,1.324,.038}},
  {.188,.201,.179,.194,.183,.078},blouse,X,.734,52,55,.003);
 pipe({0,1.274,.035},{0,1.326,.041},.083,cuff,38);
 // Apron wraps across the hips. Stitched edging uses the same cloth profile.
 auto cloth=[](float u,float t){
  float y=.541+t*.691;
  float q=(u-.5)*(2.52-1.51*smooth(sat((t-.59f)*5)));
  float r=.229-.039*t+.009*sin(u*24+2*t)*(1-t);
  return V(r*sin(q),y+.009*sin(u*20.5)*(1-t),.024+.034*t+.674*r*cos(q)+.012*sin(9*t)*cos(q));};
 grid(cloth,denim,62,52);
 for(int s:{1,-1}){
  oval(cloth(s>0,.964)+Z*.016,.0067,brass,16);
  suv::trace([&](float u){return cloth(s>0,u);},.0031,edge);
  form({cloth(s>0,.944)+Z*.007,cloth(s>0,1)+Z*.008,{s*.113,1.306,.131},{s*.109,1.328,.048},{s*.102,1.273,-.092},{s*.139,.984,-.083}},{.016,.016,.016,.018,.015,.014},denim,X,.32);
 }
 for(float t:{.023f,.981f,.604f})suv::trace([&](float u){return cloth(u,t)+Z*.001;},.0028,edge);
 grid([&](float u,float v){return cloth(.26+u*.48,.266+v*.233)+Z*.007;},M(0x38726b,LINEN),22,18);
 suv::trace([&](float u){return cloth(.26+u*.48,.498)+Z*.009;},.003,edge);
 for(int s:{1,-1}){
  V a(s*.151,1.246,.031),b(s*.229,1.014,.016),c(s*.155,.835,.202);
  form({V(.093*s,1.266,.034),a,b,c},{.053,.075,.068,.039},blouse,X,1,26,32,.004);
  pipe(mix(b,c,.74),c,.052,cuff,22,.041);
  pipe(mix(b,c,.78),mix(b,c,.799),.053,edge,26);
  V palm=c+V(-s*.041,-.012,.036);
  oval(palm,{.068,.028,.043},flesh,28);
  for(int i=0;i<4;i++){
   V v=palm+V(-s*.031,-.003,(i-1.5)*.016);
   form({v,v+V(-s*.027,-.004,.005),v+V(-s*(.047-.005*abs(i-1)),-.021,.007)},{.011,.009,.006},flesh,Z,.88,12,12);
  }
  oval(palm+V(-s*.011,.012,-.032),{.028,.014,.02},flesh,18);
 }
 Frame neck=pose({0,1.428,.095},.911,.319,-.044);face();F=neck;
 F=root;
}
}
