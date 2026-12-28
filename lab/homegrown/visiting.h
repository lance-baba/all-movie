// Face topology from the family's original portrait. New age proportions and silhouettes.
namespace kids {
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
void head(int id,float smile,float gaze,bool winter){
 bool mom=false;float puzzled=.52*(1-smile),open=1.05-.21*smile,look=0,nod=0,hug=0,speech=.08+.22*smile;
 bool small=id<2;flesh=M(id==1?0xf5b58b:id==3?0xf4bc9d:0xffcbab,SKIN);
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
  oval({s*.085,-.019,.012},{.008,.017,.004},0xd78877,24);
  auto lid=[&](float u,float v,float r=0){
   float p=2*u-1,y=.002+.003*p, h=sqrtf(max(.0f,1-p*p));
   y+=h*mix(-.004f,.001f+open*(.021f*v-.010f),sat(open*5));
   return front(s*(.036+p*.019),y,.0016+r);
  };
  grid([&](float u,float v){return lid(u,v);},0xfff7eb,40,8);
  float cx=.035*s+gaze,cy=.004-.002*(look+hug)-.002*nod;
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
   pipe(brow(u),brow(v),.0025*(1-.86*u),line,8);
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
 int base[]={0x492632,0x452c24,0x25202d,0x211f2c};
 int c=base[id];
 oval({0,.062,-.035},{.101,.109,.104},c,56);
 oval({0,.084,.006},{.098,.086,.089},c,56);
 for(int j=-12;j<=12;j++){
  float u=j/12.f,drift=id==3?.032:id==2?-.022:0;
  float b=id==1?.069+.012*sin(j*.86):id==0?.038:id==2?.079-.046*abs(u):.049+.012*sin(j*.72);
  lockOfHair({drift,.152,-.024},{.083*u-drift,.16,.097-.015*u*u},
   {.091*u,b+.007*cos(3*j)-.04*pow(abs(u),6),.108-.056*u*u},.018,j%4==0?c+0x100909:c);
 }
 for(int s:{-1,1}){
  for(int j=0;j<9;j++){
   float a=j/8.f;
   lockOfHair({s*.035,.14,-.02},{s*.12,.082,.073-.138*a},
    {s*(.081+.01*sin(j*6)),(id%2?-.016:-.07)+.019*sin(j),.044-.137*a},.02,c);
  }
  if(id==0){
   oval({s*.084,.013,-.069},{.029,.026,.029},gold,22);
   form({{s*.088,.013,-.07},{s*.134,.006,-.092},{s*.155,-.046,-.07},{s*.164,-.089,-.046}},{.016,.043,.031,.003},c);
  }
  if(id==3){
   V p(s*.037,.001,.109);ring(p,X,Y,.028,.0023,ink,48);pipe(p+X*(s*.028),{s*.086,.002,.009},.002,ink);
  }
 }
 if(id==3)pipe({-.01,.003,.109},{.01,.003,.109},.0022,ink);
 if(id==2){
  oval({0,.13,-.103},.041,red,26);
  form({{0,.127,-.097},{.036,.152,-.178},{.102,.06,-.178},{.15,-.104,-.15},{.203,-.184,-.119}},
   {.025,.058,.059,.041,.004},c,X,.83,32,38);
  for(int s:{-1,1})lockOfHair({s*.021,.138,.02},{s*.108,.083,.084},{s*.08,-.074,.069},.012,c);
 }
 if(winter){
  oval({0,.105,-.008},{.125,.109,.134},M(0xc12f23,WOOL),44);
  pipe(Y*.068,Y*.112,.126,M(0xec5130,WOOL),64,.124);
  for(int i=0;i<70;i++)pipe(disk(i*TAU/70)*.125+Y*.069,disk(i*TAU/70)*.124+Y*.111,.003,M(0xf86542,WOOL));
  oval({0,.227,-.005},.037,ivory,30);
 }
}
void bag(V p,float w,M cloth){
 Frame b=place(p,X*w,Y*w,Z*w);
 soft({0,.184,0},{.283,.368,.152},.063,cloth);
 soft({0,.127,.084},{.245,.17,.061},.03,cloth.scale(.78));
 soft({0,.137,.116},{.21,.01,.004},.002,ivory);
 soft({0,.286,.076},{.085,.04,.006},.003,ivory);
 soft({.071,.128,.121},{.011,.024,.006},.003,gilt);
 for(int s:{-1,1})soft({s*.143,.119,0},{.021,.143,.12},.01,cloth.scale(.65));
 ring({0,.351,0},X,Y,.048,.009,cloth,24);
 F=b;
}
float H[]={1.22,1.36,1.64,1.755};
void student(int id,V p,float yaw,float glance,int style=0){
 // Style 0 daily, 1 summer, 2 insulated, 3 trail
 seed=441+id;bool small=id<2,summer=style==1,winter=style==2,uniform=!small&&!style;
 float h=H[id],k=h/1.68,hs=small?.875:.968;
 Frame root=pose(p,yaw,0);
 float chin=h-.27*hs,neck=chin-.048*k,shoulder=neck-.047*k;
 float hip=h*(small?.475:.5),w=(id==3?.188f:.17f)*k;
 M coat(uniform?0xd8eeef:id==0?0xffb222:id==1?0x209e99:id==2?0xdf4c2e:0xcb4d23,LINEN);
 M stripe(uniform?0x115c9e:id==0?0x963938:0x174664,WOOL),pant(summer?0x1f5777:uniform?0x142f51:0x294259,WOOL);
 M skinTone(id==1?0xf5b58b:id==3?0xf4bc9d:0xffcbab,SKIN);
 pipe(Y*(neck-.06*k),Y*(chin+.09*k),.053*k,skinTone,30);
 for(int s:{-1,1}){
  float x=s*.098*k,z=s*(id%2?.058:.039)*k;
  V a{x,.084*k,z},b{x*.94,hip*.54,z+.018*k},c{x*.78,hip,0};
  form({a,b,c},{.049f*k,.056f*k,.076f*k},summer?skinTone:pant,X,1.1,22,30,.003);
  if(summer)form({mix(b,c,.06),c},{.081f*k,.083f*k},pant);
  if(uniform)pipe(a+X*(s*.048*k),c+X*(s*.075*k),.007*k,ivory);
  Frame shoe=pose({x,0,z},s*.11,0);
  soft({0,.019*k,.033*k},V(.115,.038,.226)*k,.017*k,winter?ink:paper);
  oval({0,.062*k,.028*k},V(.055,.053,.109)*k,winter?walnut:stripe,32);
  for(int i=0;i<3;i++)pipe({-.033*k,(.099-.005*i)*k,(.034+.018*i)*k},{.033*k,(.099-.005*i)*k,(.034+.018*i)*k},.003*k,paper);
  F=shoe;
 }
 vector<V> axis={Y*(hip-.047*k),Y*(hip+.034*k),Y*mix(hip,shoulder,.46),Y*shoulder,Y*neck};
 vector<float> width={w*.94f,w,w*.91f,w,w*.62f};
 form(axis,width,coat,X,.67,52,44,.003);
 if(!summer){
  form({Y*(hip-.05*k),Y*(hip-.015*k)},{w*.96f,w},stripe,X,.68);
  pipe(Y*(neck-.037*k),Y*(neck+.02*k),.083*k,stripe,36);
  auto zipper=[&](float r){return spline(axis,r)+Z*(spline(width,r)*.67+.003*k);};
  for(int j=0;j<44;j++)pipe(zipper(j/44.f),zipper((j+1)/44.f),.0045*k,ink,10);
  pipe(zipper(1),{0,neck+.019*k,.085*k},.0046*k,ink,10);
  soft(zipper(.706)+Z*(.006*k),V(.013,.024,.006)*k,.002,brass);
  if(uniform){
   for(int s:{-1,1})form({{s*w*.35,neck-.012*k,.017},{s*w*.69,shoulder-.033*k,.062*k},{s*w*.87,shoulder-.101*k,.034*k}},{.044f*k,.035f*k,.026f*k},stripe);
  }
 }

 if(winter)form({Y*(neck-.033),Y*(neck+.02),Y*(neck+.052)},{.111f*k,.128f*k,.105f*k},M(0xe13f23,WOOL));
 for(int s:{-1,1}){
  V a(s*(w-.014*k),shoulder-.031*k,0),b(s*(w+.054*k),shoulder-.282*k,(-.014+s*.037)*k),c(s*(w+.052*k),shoulder-(s==1?.484:.502)*k,(s==1?.129:.045)*k);
  form({a,b,c},{.062f*k,.048f*k,.032f*k},summer?skinTone:coat,X,1,24,30,.002);
  form({a+X*(-s*.032*k),a,mix(a,b,summer?.56:.76)},{.049f*k,.067f*k,.057f*k},uniform?stripe:coat,X,1,24,24,.002);
  if(!summer)pipe(mix(b,c,.82),c,.041*k,stripe,20,.037*k);
  if(winter){oval(c+V(0,-.041,.012)*k,V(.049,.088,.06)*k,stripe,22);oval(c+V(-s*.026,-.038,.068)*k,V(.021,.04,.023)*k,stripe,18);continue;}
  oval(c+V(0,-.043,.007)*k,V(.025,.065,.044)*k,skinTone,24);
  for(int i=0;i<4;i++){
   V q=c+V(0,-.066,.033-i*.017)*k;
   pipe(q,q+V(-.013*s,-.061+.006*abs(i-1),-.004)*k,.009*k,skinTone,10,.007*k);
  }
  oval(c+V(-s*.018,-.044,.044)*k,V(.012,.031,.012)*k,skinTone,14);
 }
 if(!style){
  Frame back=pose({0,shoulder-.336*k,-.17*k},PI,0);bag({},k,small?stripe:ink);F=back;
  for(int s:{-1,1})form({{s*.095*k,shoulder-.02*k,-.157*k},{s*.114*k,shoulder+.057*k,0},{s*.103*k,shoulder+.038*k,.096*k},{s*.092*k,shoulder-.043*k,.129*k},{s*.092*k,shoulder-.094*k,.118*k},{s*.103*k,shoulder-.25*k,.103*k},{s*.17*k,hip+.116*k,.055*k},{s*.175*k,hip+.099*k,-.071*k},{s*.098*k,hip+.107*k,-.153*k}},
   {.018f*k,.017f*k,.017f*k,.017f*k,.017f*k,.016f*k,.016f*k,.014f*k,.012f*k},ink,X,.45,14,48);
 }
 Frame g=pose({0,h-.168*hs,.023*k},glance,small?-.264:.026,id==0?.073:id==2?-.062:0);
 place({},X*hs,Y*hs,Z*hs);head(id,id==3?.18:.76,glance*.007,winter);F=g;F=root;
}
}
