// Face topology from the family's original portrait. New age proportions and silhouettes.
namespace street {
// Original portrait in metres. Eyes are curved inlays, not screen-space sprites.
float faceZ(float x,float y){
 float z=.094f-1.73f*(y+.009f)*(y+.009f)-3.7f*x*x;
 return z+.011*gauss(x/.007)*gauss((y+.026)/.016);
}
V front(float x,float y,float r=.001){return {x,y,faceZ(x,y)+r};}
M hair(0x292434),line(0x241723),flesh(0xffc5a1,SKIN);
void lockOfHair(V start,V mid,V tip,float w,int col){
 auto strand=[&](float u,float v){
  V center=mix(mix(start,mid,v),mix(mid,tip,v),v);
  V tangent=mix(mid-start,tip-mid,v).unit(),n=(center-Y*.04).unit();
  V axis=tangent.cross(n).unit();
  float r=w*powf(sat(1-v),.63)*(.85+.45*sin(PI*v));
  return center+axis*(u*r)+n*(r*.47*(1-u*u));
 };
 for(int j=0;j<10;j++){
  float x=j*.2-1;
  M tone=M(col).scale(j==0||j==9?.44:j==3?1.42:1);
  for(int k=0;k<14;k++){
   float f=k/14.f,g=(k+1)/14.f;
   quad(strand(x,f),strand(x+.2,f),strand(x+.2,g),strand(x,g),tone);
  }
 }
}
void head(int id,float smile,float gaze,float eyeline){
 bool mom=id; float puzzled=.97*(1-smile),open=(id?1.04:.84)-.24*smile,look=eyeline,nod=0,hug=0,speech=(beat==1||beat==2&&id||beat==3&&!id||beat==4&&id)?.58:.58-.42*smile;
 bool small=!id;flesh=M(id?0xd08d69:0xf3b188,SKIN);
 vector<float> widths={.005,.043,.061,(small?.078:.074),.081,.085,.086,.081,.065,.042,.001};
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
  oval({s*.085,-.019,.012},{.008,.017,.004},id?0x93513c:0xd8886b,24);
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
   int col=d>.0091||d<.0049?0x1a131e:dy>.001?0x412432:dy>-.004?id?0x6a4626:0x875336:0xe99e46;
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
   pipe(brow(u),brow(v),(id?.0025:.0039)*(1-.77*u),line,8);
  }
  V edge=lid(1,1,.001);
  stroke3(edge,edge+V(.004*s,.002,0),edge+V(.006*s,.005,-.001),.00134,line);
  for(int i=0;i<3;i++){
   float x=s*(.042+.004*i);
   pipe(front(x,-.019),front(x+.002,-.014),.00044,id?0xb55641:0xe98f73);
  }
 }
 stroke3(front(.002,-.026),front(-.005,-.034,.002),front(.001,-.034,.002),.00084,0x984f49);
 float mouth=speech*(mom?.017f:.023f);
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.063+x*x*(.009*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mom)for(int j=0;j<30;j++)pipe(lip(j/30.f,.92),lip((j+1)/30.f,.92),.00145,0xbd6460,8);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
 int c=id?0x46272a:0x2a2330;
 oval({0,.053,-.045},{.103,.11,.097},c,46);
 oval({0,.086,.008},{.096,.078,.081},c,48);
 if(id){
  // Raised curly puff gathered by a saffron scarf.
  for(int j=0;j<43;j++){
   float t=j*2.4,v=.013*sqrtf(j);
   V tuft(v*cosf(t),.159+.042*cosf(1.7*j),-.071+v*sinf(t));
   oval(tuft,V(R(.031,.043)),M(c).scale(R(.68,1.38)),18,.08);
   for(int k=0;k<16;k++)oval(tuft+ball()*.036,V(R(.008,.018)),M(c).scale(R(.67,1.55)),8,.08);
  }
  Frame wrap=pose({0,.113,-.022},0,.23);
  pipe(-Y*.016,Y*.016,.105,lemon,54,.101);
  ring(Y*.012,X,Z,.104,.0038,ivory,54);
  oval({.071,0,.078},{.021,.015,.023},lemon,22);
  for(int s:{-1,1})form({{.071,0,.078},{.071+s*.026,.014,.088},{.071+s*.043,.029,.08}},{.007,.017,.002},lemon,Z,.51,14,11);
  F=wrap;
  for(int j=0;j<19;j++){
   float t=(j-9)*PI/18;
   oval({.081*sin(t),.058+.024*cos(t)+.012*sin(2*j),.079*cos(t)},V(.022+.006*sin(j*2.8)),M(c).scale(R(.83,1.46)),22,.04);
  }
  for(int s:{1,-1}){
   ring({.089*s,-.059,.013},X,Y,.019,.0021,gilt,38);
   oval({.089*s,-.041,.014},.0045,gold,14);
   for(int i=0;i<25;i++)oval({s*(.083+.007*sin(i*.78)),-i*.003+.036,.043+.006*cos(i*.78)},.0065,c,10);
   for(int i=0;i<12;i++)oval(front(s*R(.022,.059),R(-.027,-.012),.0011),V(.0013,.0011,.0003),0x82432b,10);
  }
 }else{
  // Strong side part and a single light streak along the comb.
  for(int j=-22;j<=22;j++){
   float t=j/22.f;
   float b=.066+.023*cos(t*4+.16)-.049*pow(abs(t),5);
   lockOfHair({-.028,.13,-.036},{.112*t-.044,.169+.011*cos(t*3.5),.125-.023*t*t},
    {.095*t,b,.099-.049*t*t},.016,j==15||j==16?0x76685e:j%6?c:0x39303a);
  }
  for(int s:{-1,1}){
   for(int i=0;i<18;i++){
    float t=i/17.f;
    lockOfHair({s*.04,.139,-.022},{s*.119,.082,.06-.136*t},{s*.085,-.013-.025*t,.042-.133*t},.014,i%5==0?0x635852:c);
   }
   for(int j=0;j<12;j++){
    float a=j/12.f;
    stroke3(front(s*.001,-.047,.002+a*.002),front(s*.014,-.043-.007*a,.004),front(s*(.028-.004*a),-.054-.004*a,.001),.002,j%5?c:0x665849,.0007);
   }
  }
  for(int j=-10;j<=10;j++)
   stroke3(front(j*.0014,-.085+.002*cos(.4*j),.002),front(j*.0013,-.091,.002),front(j*.0016,-.103+.00012*j*j,.002),.00143,j%4?c:0x675854);
 }
}
void carry(int s,float base,float z){
 // Four fingers support the bottom. Thumb lies against the side panel.
 Frame save=place({s*.17,base,z-.015},X*s,Y,Z);
 V a(.044,-.011,-.066);
 oval({.044,-.011,-.056},{.024,.021,.022},flesh,32);
 form({a,{.029,-.01,-.032},{.004,-.012,.002},{-.01,-.009,.013}},
      {.023,.023,.02,.012},flesh,Y,.994);
 oval({.014,-.014,.008},{.026,.017,.041},flesh,28);
 for(int j=0;j<4;j++){
  Samples finger;
  float dz=.038-j*.018,len=.062-(j==3?.014:j==0?.006:0);
  form({{.018,-.013,dz},{-.016,-.009,dz},{-.042,-.009,dz},{-len,-.008,dz-.002},{-len-.005,-.008,dz-.002}},
    {.009,.009,.0086,.007,.003},flesh,Y,1,14,15);
  finger.report("pad",s,[](V q){return q.x<-.004f?-q.y:999.f;});
 }
 Samples thumb;
 form({{.03,-.008,-.022},{.016,.013,-.024},{.011,.032,-.01},{.009,.046,.009},{.009,.048,.014}},
  {.015,.013,.011,.009,.005},flesh,X,.92);
 thumb.report("thumb",s,[](V q){return q.y>.005?q.x:999.f;});
 oval({.017,.041,.005},{.002,.007,.006},flesh.scale(1.24),14);
 F=save;
}
void hold(int s,float bar,float z){
 Frame save=place({s*.091,bar,z},X*s,Y,Z);
 oval({.018,.028,-.052},{.024,.0198,.024},flesh,32);
 form({{.019,.029,-.061},{.006,.026,-.028},{0,.029,0},{0,.024,.011}},
  {.022,.035,.039,.035},flesh,X,.49);
 for(int j=0;j<4;j++){
  Samples curl;
  float x=(j-1.5)*.018;
  form({{x,.029,.004},{x,.021,.018},{x,.002,.025},{x,-.016,.02},{x,-.023,.007},{x,-.022,-.001}},
    {.010,.0097,.0092,.0087,.007,.004},flesh,X,1,14,24);
  oval({x,-.022,.015},{.0056,.0036,.0057},flesh.scale(1.3),14);
  curl.report("bar",s,[](V q){return hypotf(q.y,q.z)-.01613f;});
 }
 form({{-.018,.017,-.037},{-.032,.004,-.027},{-.041,-.015,-.02},{-.042,-.019,-.007}},
  {.016,.013,.01,.008},flesh,X);
 F=save;
}
void actor(int id){
 seed=id?4189:17791;
 bool give=id && beat==0;
 bool freeHand=(id&&beat>=2&&beat!=4)||(!id&&beat==4);
 int dir=id?-1:1;
 float h=id?1.512:1.64,k=h-.198;
 V zhou[]={{-.385,0,-.095},{},{-.294,0,.024},{-.227,0,-.134},{-.392,0,.111}};
 V mira[]={{.358,0,.12},{0,0,.067},{.46,0,-.034},{.604,0,.102},{.225,0,-.124}};
 float za[]={.286,0,.22,.193,.646},ma[]={-.142,-.24,-.47,-.58,-.21};
 Frame root=pose(id?mira[beat]:zhou[beat],id?ma[beat]:za[beat],0);
 M cloth=id?M(0xf8deab,WOOL):navy,slack(id?0x723f39:0x243143,WOOL);
 float z=.393,base=k-.326,bar=id?.986:1.043;
 if(give)stackOfThree({0,base,z});
 else if(!freeHand){
   if(beat<3)readyCart(bar,beat);
   else porter(bar,beat-2);
 }
 float smile[5][2]={{.71,-.09},{0,.98},{.104,.99},{.98,.012},{.046,.958}};
 float yaw[5][2]={{.633,.412},{0,.56},{.152,-.55},{.799,-.143},{.031,-.847}};
 float down[5][2]={{.116,-.122},{0,.102},{.329,-.077},{.061,.396},{.384,-.066}};
 Frame neck=pose({give?.074f:down[beat][id]>.26?.026f:0,h,down[beat][id]>.26?.057f:.021f},yaw[beat][id],down[beat][id],dir*(give?.384:beat>=3?.107:.028));
 head(id,smile[beat][id],(beat==1?1:dir)*.0042,down[beat][id]>.18?2.27:-.26);
 F=neck;
 pipe({0,k-.046,0},{give?.074f:down[beat][id]>.26?.026f:0,h-.039,down[beat][id]>.26?.048f:.015f},.063,flesh,32,.052);
 float hip=h*.524,w=id?.174:.209;
 form({{0,hip-.071,0},{0,hip+.064,0},{0,k-.143,0},{0,k-.03,0},{0,k+.037,0},{0,k+.066,0}},
  {w*1.129f,w*1.035f,w*.998f,w,w*.88f,.078},cloth,X,.665,54,62,.004);
 pipe({0,k+.025,0},{0,k+.076,.01},.088,cloth,50,.074);
 if(id){
  for(int s:{-1,1}){
   form({{s*.104,k,-.088},{s*.109,k+.061,-.007},{s*.099,k+.027,.074},{s*.086,k-.096,.126}},
    {.016,.018,.018,.015},teal,X,.38);
   oval({s*.086,k-.089,.128},{.007,.007,.003},gilt,14);
  }
  grid([&](float u,float v){
   float a=(u-.5)*(1.99+1.34*smooth(sat((v-.22)*8)));
   return V(.204*sin(a),mix(k-.072f,hip-.238f,v),(.134+.025*v+.005*sin(a*8)*v)*cos(a));},teal,48,20);
  soft({0,k-.164,.14},{.111,.071,.008},.004,teal.scale(1.25));
  pipe({0,k-.164,.144},{0,k-.164,.147},.018,gold,22);
  oval({.01,k-.141,.146},{.011,.005,.001},mint,14);
 }else{
  for(int s:{1,-1}){
   // Folded lapel, piped edge, stitched yoke.
   auto collar=[&](float u,float v){
    float x=s*mix(.009f+.05f*v,.087f+.037f*v,u);
    float y=k+mix(-.004f-.045f*u,.079f-.034f*u,v);
    float r=y-k;
    float z=.147*sqrtf(1-x*x/.055)-.063*powf(sat((r-.014)*15.4),1.83f)+.0034*sinf(v*PI);
    return V(x,y,z);};
   grid(collar,navy.scale(.528),18,24);
   for(int j=0;j<16;j++){
    float a=j/16.f,b=(j+1)/16.f;
    pipe(collar(a,0),collar(b,0),.0019,navy.scale(1.18),9);
    pipe(collar(1,a),collar(1,b),.0017,navy.scale(1.18),9);
   }
   grid([&](float u,float v){float t=(.061+u*.957);return V(s*.213*sin(t),k-.089+.033*u*u+.016*v,.142*cos(t));},lemon,32,3);
  }
  for(int i=0;i<3;i++){
   grid([&](float u,float v){
    float a=.242+.487*u,h=k-.172+.052*v;
    if(i==1){a=.307+.313*u;h=k-.14+.009*v;}
    if(i==2){a=.307+.218*u;h=k-.158+.007*v;}
    return V(.215*sin(a),h,(.145+.001*i)*cos(a));},i==0?ivory:i==1?navy:red,20,3);
  }
  soft({0,k-.209,.143},{.021,.352,.009},.004,navy.scale(.84));
  for(int i=0;i<5;i++)oval({0,k-.055-i*.076,.148},{.005,.005,.003},ink,16);
 }
  for(int s:{-1,1}){
  float x=s*(id?.105:.12),p=.07*s*dir-.027;
  V ankle(x*1.27,.102,p);
  form({{x*.82,hip+.052,.002},{x*.9,hip-.074,0},{x*1.11,hip*.54,.044+p*.4},{x*1.27,.182,p},ankle},
   {.087,.101,.079,.065,.059},slack,X,1.02,26,35,.005);
  Frame shoe=pose({ankle.x,0,ankle.z},s*.146,0);
  grid([&](float a,float b){
   float r=1-.084*powf(2*b-1,4),t=a*TAU;
   return V(.066*cosf(t)*r,.044*b,.046+.131*sinf(t)*r);
  },ivory,42,15);
  pipe({0,.0001,.044},{0,.044,.044},.053,ivory,28);
  for(int j=0;j<40;j++){
   auto rim=[&](int a){return V(.066*cosf(a*TAU/40),.038,.046+.131*sinf(a*TAU/40));};
   pipe(rim(j),rim(j+1),.003,id?red:navy,7);
   tri({0,.043,.046},rim(j),rim(j+1),ivory);
  }
  oval({0,.064,.044},{.065,.053,.132},id?red:ink,32);
  oval({0,.082,-.012},{.064,.064,.069},id?red:ink,26);
  for(int i=0;i<4;i++)pipe({-.035,.112-i*.004,.053+i*.016},{.035,.112-i*.004,.053+i*.016},.0035,ivory);
  F=shoe;
  V shoulder(s*(w-.021),k-.013,0),elbow(s*(w+.069),k-.286,.065);
  V wrist=give?V(s*.214,base-.011,z-.060):V(s*.107,bar+.028,.303);
  if(freeHand){
   elbow={s*(w+.119),k-.233,-.037};
   wrist={s*(w+.021),k-.441,.034};
  }
  V mid=mix(elbow,wrist,.48);
  form({{s*(w-.088),k-.014,0},{s*(w-.042),k-.006,0},shoulder,mix(shoulder,elbow,.52),elbow,mid,mix(elbow,wrist,.65)},
    {.055,.069,.071,.069,.061,.054,.049},cloth,Z,1,36,44,.003);
  pipe(mid,mix(elbow,wrist,.665),.055,id?ivory:ink,32,.049);
  pipe(mix(elbow,wrist,.59),mix(elbow,wrist,.622),.055,id?lemon:gold,32);
  form({mid,mix(elbow,wrist,.702),mix(elbow,wrist,.883),wrist}, {.046,.038,.029,.024},flesh,X,.88);
  if(give)carry(s,base,z);
  else if(!freeHand)hold(s,bar,.347);
  else{
   Frame hand=place(wrist,X*s,Y,Z);
   form({{.003,.014,0},{.004,-.011,0},{-.007,-.039,.024},{-.019,-.067,.04}},
       {.023,.021,.019,.016},flesh,X,1.64);
   for(int i=0;i<4;i++){
    V a(-.02,-.048+i*.003,.003+i*.018);
    form({a,a+V(-.013,-.022,.016),a+V(-.034,-.04,.04),a+V(-.054,-.046,.045)}, {.009,.009,.008,.005},flesh,X,1,14,14);
   }
   form({{.004,-.003,.018},{.008,-.016,.043},{-.012,-.028,.071},{-.03,-.026,.081}}, {.013,.014,.01,.006},flesh,X);
   F=hand;
  }
 }
 F=root;
}
}
