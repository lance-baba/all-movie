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
float lean(float time){return -.24*smooth(sat((time-9.12)/.53))+.24*smooth(sat((time-10.29)/.18));}
void player(int id){
 bool dad=id==1,mom=id==2;
 bool son=id==0;
 float bell=ramp(8.26,8.66), shock=ramp(14.73,15.35), protective=ramp(19.63,20.02);
 float look=dad?span(18.2,18.98,19.98,20.49):mom?.55*ramp(5.49,6.33):son?.62*(1-ramp(3.03,3.36))+.87*span(14,14.5,14.9,15.34):0;
 float joy=son?span(7.21,7.82,8.21,8.52):0;
 float smile=dad?.05+.22*protective:mom?.93:son?.12+.87*joy:.87;
 float puzzled=son?.63+.35*bell:dad?.23+.68*protective:.04;
 float nod=dad?beat(17.9,.18):mom?beat(4.90,.16):son?.64*beat(4.15,.19)+.9*beat(16.4,.19):.88*beat(9.85,.17);
 float tilt=dad?-.075*protective:mom?.075+.072*ramp(5,6):son?-.07+.15*bell-.17*shock:.021;
 float pitch=.018+.39*look+.136*nod-.14*joy+.024*sin(t*3+id)-.1*shock*son;
 float yaw=dad?.09-.24*protective:mom?-.26+.12*look:son?.29+.16*sin(15*t)*span(3,3.28,4.16,4.46)-.69*bell+.73*shock:.11;
 float blink=joy*.96;
 for(float b:{3.27f,5.02f,8.17f,10.46f,15.04f,17.24f,19.64f})blink=max(blink,beat(b,.079));
 float open=(1-blink)*(1.02-.21*smile-.19*dad+.21*shock*son);
 Frame save=pose({-.099*sin(tilt),1.659+.004*sin(t*3+id)-.016*nod-.021*look,.045+pitch*.087},yaw,pitch,tilt);
 float hug=0;
 vector<float> widths={.005,.043,.061,.074,.081,.085,.086,.081,.065,.042,.001};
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
  float gaze=.004*(sin(yaw*2)-look)+.0025*beat(3.49,.18);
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
 float mouth=speech*.018;
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.055+x*x*(.008*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
 if(dad){
  for(int s:{-1,1}){
   V c(.036*s,.002,.112);
   ring(c,X,Y,.029,.0023,0x34272b,48);
   pipe(c+X*(.029*s),{s*.085,-.001,.005},.0023,iron);
   for(int i=0;i<12;i++)pipe(front(s*.002*i,-.039-.00025*i,.002),front(s*(.002*i+.009),-.045-.00036*i,.002),.0017,0x4f4140);
   stroke3(front(.043*s,-.033),front(.048*s,-.047),front(.045*s,-.06),.00075,0xc37e65);
  }
  pipe({-.008,.005,.112},{.008,.005,.112},.0022,iron);
  oval({0,.093,-.02},{.102,.076,.104},0x514643,42);
  for(int k=-12;k<13;k++){
   float r=k/12.f;
   lockOfHair({-.04,.131,-.05},{r*.103,.161,.081},{.093*r,.088-.093*powf(abs(r),4),.086-.058*r*r},.024,k%3?0x4c4242:0x746969);
  }
  for(int s:{1,-1})oval({s*.082,.046,-.013},{.017,.062,.061},0x978781,32);
  F=save;return;
 }
 if(mom){
  oval({.03,.126,-.117},{.069,.071,.069},0x321d1e,42);
  oval({0,.028,-.052},{.112,.139,.109},0x351f24,48);
  for(int s:{-1,1}){
   for(int k=0;k<14;k++){
    float r=k/13.f;
    lockOfHair({-.025,.145,-.02},{s*(.07+.04*r),.17-.09*r,.117-.048*r},
     {s*(.073+.018*r),.062-.166*r,.052-.073*r},.032,k%3?0x48282a:0x683433);
   }
   pipe({s*.088,-.031,.026},{s*.088,-.055,.031},.0015,gilt);
   oval({s*.088,-.06,.031},{.008,.009,.008},ivory,20);
  }
  F=save;return;
 }
 // Tapered indigo locks, a swept fringe and a moving part.
 oval({0,.042,-.042},{.101,.12,.091},hair,54);
 oval({0,.088,0},{.096,.083,.094},hair,56);
 seed=192;
 for(int s:{-1,1})for(int j=0;j<11;j++){
  float a=j*.21;float l=R(-.055,-.012);
  lockOfHair({s*.054,.124,0},{s*(.115-.016*a),.087,R(-.068,.069)},
   {s*(.086+R(-.007,.02)),l,.057-.064*a},R(.016,.029),0x322838);
 }
 for(int i=-9;i<=9;i++){
  float k=i/9.f,d=i<2?-1:1;
  float z=.111-.069*k*k;
  lockOfHair({.019,.149,-.022},{k*.094,.16,z+.008},
   {k*.092+d*.006+.003*sin(t*3+i),.021+.033*abs(k)+R(-.023,.026),z+.005},R(.017,.032),i%3==0?0x433242:0x312738);
 }
 if(id==3){
  oval({0,.119,0},{.124,.092,.132},0x163753,48);
  oval({0,.087,.109},{.116,.012,.091},0x123054,40);
  oval({0,.09,.112},{.114,.009,.091},0xffb520,40);
  for(int i=0;i<3;i++)box({.016*i-.016,.13,.133},{.011,.027-i*.006,.004},0xffae18);
 }
 F=save;
}
