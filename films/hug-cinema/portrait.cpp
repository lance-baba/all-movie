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
void youth(){
 float hug=span(18.1,18.72,20.83,21.44),look=span(11.65,12.19,18.04,18.63);
 float puzzled=span(2.53,3.03,4.21,4.8)+span(21.44,21.92,23.25,24);
 float nod=.39*beat(4.15,.32)+.23*beat(16.7,.28)+.43*beat(22.81,.48);
 float tilt=-.08+.12*beat(3.91,.46)+.14*beat(17.25,.42);
 float pitch=.072+.52*hug+.46*look+nod+.18*beat(19.92,.5)+.03*sin(4*t);
 float yaw=-.09-.35*hug-.27*look+.28*span(2.64,3.2,4.94,5.45)+.18*span(10,10.67,11.65,11.9)+.07*sin(2.4*t);
 float blink=0;
 for(float b:{2.99f,4.54f,10.23f,11.81f,14.18f,16.49f,17.33f,19.23f,22.52f,23.25f,24.04f})blink=max(blink,beat(b,.073));
 float smile=span(4.21,5.12,11.63,11.81)+span(16.15,17.2,20.91,21.4)+ramp(23.69,24.3);
 blink=max(blink,span(19.35,19.68,20.36,20.76));
 float open=(1-blink)*(.96-.26*smile+.12*puzzled);
 Frame save=pose({-.019*hug,1.659+.003*sin(4*t)-.012*nod,.043+pitch*.096},yaw,pitch,tilt);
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
  float cx=.035*s+gaze,cy=.002-.005*(look+hug)-.002*nod;
  for(int i=0;i<46;i++)for(int j=0;j<22;j++){
   float u=(i+.5f)/46,v=(j+.5f)/22;
   V q=lid(u,v);
   float dx=q.x-cx,dy=q.y-cy,d=sqrtf(dx*dx+.78f*dy*dy);
   if(d>.0108f)continue;
   int col=d>.0091||d<.0049?0x1a131e:dy>.001?0x412432:dy>-.004?0x895038:0xe99e46;
   if(hypotf(dx+.003,dy-.004)<.0024||hypotf(dx-.004,dy+.004)<.001)col=0xffffff;
   auto cell=[&](int a,int b){return lid(a/46.f,b/22.f,.00045);};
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
 float mouth=speech*.015+.003*beat(12,.24);
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.055+x*x*(.005*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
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
 F=save;
}
