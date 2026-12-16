struct MovingFace {int index;Face rest;};
vector<MovingFace> yellow;
int slot=-1;
V rest(-1.12,.677,-1.24);
void isolateCushion(){
 for(int j=0;j<home::bindings.size();j++)
  if((home::bindings[j].frame.o-rest).len()<.001)slot=j;
 if(slot<0)exit(4);
 for(int j=0;j<sets[0].tri.size();j++)if(sets[0].mat[j].k==32+slot)yellow.push_back({j,sets[0].tri[j]});
}
void sofa(){
 float lift=span(.07,.86,1.51,2.34);
 V offset=V(.196,.259,.082)*lift;
 home::bindings[slot].frame.o=rest+offset;
 for(auto&v:yellow)sets[0].tri[v.index]={v.rest.a+offset,v.rest.b+offset,v.rest.c+offset};
 auto old=place(rest-Y*.677);
 V p=V(0,.677,0)+offset;
 if(t<2.5){
  // Hold the front of the pillow in its own frame. The fingertips follow its bulge.
  auto base=pose(p,.24,-.25,-.25);
  int begin=sets[0].tri.size();
  supportedHand({.276,.065,.084},{.162,.066,.087},-X,Y);
  pipe({.272,.065,.084},{.51,.14,.44},.039,jacket,28,.068);
  auto shell=[&](V &v){
   V d=v-F.o;
   float x=d.dot(F.x)/.205,y=d.dot(F.y)/.194;
   if(abs(x)>1.1||abs(y)>1.1)return;
   float k=(1-min(1.f,x*x*.92f))*(1-min(1.f,y*y*.9f));
   float depth=.011+.105*powf(k,.54)+.018*sin(x*3+y);
   v=v+F.z*max(0.f,depth-d.dot(F.z));
  };
  for(int j=begin;j<sets[0].tri.size();j++){
   Face &f=sets[0].tri[j];shell(f.a);shell(f.b);shell(f.c);
  }
  F=base;
  // Reach from the aisle only after the lower corner clears the seat.
  float reach=span(.54,1.04,1.49,1.97);
  V palm(-.114+.151*span(.95,1.43,1.52,1.98),.596-.078*reach,.615-.575*reach);
  V dir=V(.34,0,-1).unit(),side=Y.cross(dir);
  auto tmp=place(palm,dir,side,Y);
  supportedHand({-.111,0,.04},{},X,Y);
  pipe({-.11,0,.04},{-.507,.018,.187},.037,jacket,28,.066);
  F=tmp;
 }
 F=old;
}
// Step right, bring the trailing foot in, listen, then step back left.
float foot(int s){
 return -.285+.118*s+.359*(s>0?span(5.43,5.85,7.15,7.55):span(5.89,6.26,6.72,7.12));
}
float liftFoot(int s){
 auto arc=[](float a,float b){float u=ramp(a,b);return 4*u*(1-u);};
 return .061*(s>0?arc(5.43,5.85)+arc(7.15,7.55):arc(5.89,6.26)+arc(6.72,7.12));
}
float walk(){return -.285-.03*beat(5.47,.1)+.359*span(5.57,6.16,6.85,7.46)+.025*beat(6.74,.09);}
float lower(){
 float d=max(abs(foot(-1)-walk()),abs(foot(1)-walk()))-.101;
 return .856-sqrtf(.856*.856-d*d);
}
V bend(V a,V b,V pole,float l1,float l2){
 V d=b-a,n=d.unit();
 float along=(l1*l1-l2*l2+d.dot(d))/(2*d.len());
 return a+n*along+(pole-n*pole.dot(n)).unit()*sqrtf(max(0.f,l1*l1-along*along));
}
void sleeve(V a,V b,M m){
 V elbow=bend(a,b,{a.x<0?-.32:.32,-1,-.62},.303,.266);
 form({a,mix(a,elbow,.52),elbow,mix(elbow,b,.48),b},{.066,.067,.057,.053,.039},m,X,.97,38,40,.002);
 V dir=(b-elbow).unit();
 pipe(b-dir*.032,b+dir*.009,.045,welt,28,.038);
}
float rise(){return ramp(11.58,12.85);}
void keys(V grip){
 auto old=pose(grip,0,0,.18*sin(13*t)*(.25+beat(12.85,.45)));
 ring(-Y*.014,X,Y,.014,.0019,chrome,110);
 for(int i:{-1,1}){
  auto f=pose({.009*i,-.024,-.003},0,0,i*(.52+.19*sin(12*t)));
  M metal=i==1?brass:chrome;
  ring(-Y*.007,X,Y,.0077,.0028,metal,90);
  box(-Y*.03,{.009,.041,.003},metal);
  for(int k=0;k<4;k++)box({.005,-.028-k*.006,0},{.005+.002*(k%2),.003,.003},metal);
  F=f;
 }
 tag({0,-.047,.006},1.12,.07*sin(t*8),true);
 F=old;
}
void person(bool girl,float amp){
 auto saved=pose(girl?V(.369,-.071,.59):V(walk(),-lower(),.61),girl?-.29f:0,0);
 speech=amp;
 actor(girl?2:0);
 M cloth=girl?knit:jacket;
 for(int s:{-1,1}){
  float u=s;
  V hip(u*.101,.91,0);
  V ankle=girl?V(.108*u,.054,0):V(foot(s)-walk(),.054+lower()+liftFoot(s),0);
  V knee=bend(hip,ankle,Z,.438,.427);
  form({hip,mix(hip,knee,.38),knee,mix(knee,ankle,.6),ankle},{.098,.094,.078,.067,.064},lapel,X,1,30,30);
  oval(ankle+V(0,-.004,.06),{.079,.049,.14},iron,22);
  oval({u*(girl?.157:.181),1.396,.012},{girl?.065:.074,.077,.076},cloth,32);
  if(girl||s<0||t<9){
   if(!girl&&t>=9&&t<11){
    float tap=span(9.67,10.03,10.41,10.81);
    float depth=.059*beat(10.04,.067)+.059*beat(10.36,.067);
    float turn=1.37*(1-tap);
    V forward(cos(turn),-sin(turn),0),up(sin(turn),cos(turn),0);
    V palm=mix(V(-.237,.823,.1),V(-.128,1.008,.225-depth),tap);
    V joint=palm-forward*.054+up*.012-Z*.008;
    sleeve({-.181,1.396,.012},joint,cloth);
    auto frame=place(palm,forward,up,Z);
    palm={};
    oval(palm,{.067,.044,.025},skin,26);
    for(int j=0;j<4;j++){V a=palm+V(.032,-.028+.017*j,0);pipe(a,a+V(.065-.004*abs(2-j),-.016,.001),.009,skin,14,.007);}
    oval(palm+V(.016,.041,0),{.035,.013,.015},skin,18);F=frame;continue;
   }
   float swing=girl?0:(liftFoot(-s)-liftFoot(s));
   V wrist(u*(.244+.37*abs(swing)),.879+.17*abs(swing),.1+swing);
   if(!girl)sleeve({u*.181,1.396,.012},wrist,cloth);
   else
   form({{u*(girl?.142:.17),1.43,0},{u*(girl?.19:.234),1.35,0},{u*(girl?.207:.255),1.16,.021},wrist},{.053,.07,.06,.041},cloth,X,.95,30,35,.004);
   oval(wrist-Y*.035,{.032,.052,.022},skin,26);
   for(int j=0;j<4;j++){
    V knuckle=wrist+V(.015*(j-1.5),-.071,0);
    pipe(knuckle,knuckle+V(-.009*u,-.058+.009*abs(j-1),-.011),.009,skin,12,.007);
   }
  }
 }
 if(!girl){
  if(t>=9){
  float up=rise(),reach=ramp(10.61,11.38);
  float seek=span(10.65,11.16,11.18,11.41);
  V grip(.282-.171*reach+.029*up,.797+.214*reach+.366*up+.125*seek,.131-.006*reach+.244*up+.069*seek+.055*span(11.58,11.99,12.08,12.69));
  grip=grip+Y*(.041*span(13.32,13.74,14.18,14.69));
  float angle=1.77*(1-reach)-1.32*ramp(11.85,12.96);
  V across(cos(angle),sin(angle),0),vertical(-sin(angle),cos(angle),0);
  V pivot=grip;
  V wrist=across*.105+vertical*.05-Z*.022;
  sleeve({.181,1.396,.012},grip+wrist,cloth);
  auto parent=place(grip,across,vertical,Z);
  wrist={.105,.05,-.022};grip={};
  // Grip the split ring between the index finger and thumb.
  int start=sets[0].tri.size();
  form({wrist,grip+V(.07,.024,-.016),grip+V(.045,.008,-.014)},{.026,.038,.028},skin,Y,.7,22,26);
  for(int k=0;k<4;k++){
   V a=grip+V(.055,.03-k*.016,-.013);
   form({a,a+V(-.028,.004,0),grip+V(.006+.008*k,.015-.013*k,-.008),grip+V(.005+.012*k,.001-.013*k,-.005)},
    {.011,.0095,.009,.006},skin,Z,1,16,18);
  }
  form({grip+V(.073,.032,0),grip+V(.034,.024,.016),grip+V(.006,.004,.01),grip+V(-.003,0,.007)},{.017,.014,.011,.003},skin,Y,1,18,18);
  oval(grip+V(.009,.005,.018),{.008,.006,.002},0xf4b292,16);
  // Keep the hidden end of the flexible keychain behind the sloping welt.
  F=parent;
  if(t>=11.4)keys(pivot+Z*(.012*ramp(11.91,12.66)));
  if(t>=11.13){
   if(t<12.2){
    auto tuck=[&](V &p){
     V delta=p-F.o;
     float x=delta.dot(F.x),y=delta.dot(F.y),z=delta.dot(F.z);
     float line=1.111-(x-.046)*1.015;
     float blend=smooth(sat((line+.018-y)/.024));
     p=p-F.z*(blend*max(0.f,z-.05f));
    };
    for(int j=start;j<sets[0].tri.size();j++){
     Face &tri=sets[0].tri[j];tuck(tri.a);tuck(tri.b);tuck(tri.c);
    }
   }
  }
  }
  if(t>5.25&&t<9.39){
   float k=fmod(t-5.25,.8);
   if(k<.39)for(int j=0;j<2;j++){
    auto sound=[&](float a){return V(.159,1.038,.253)+V(cos(a),sin(a),0)*(.055+.024*j+.065*k);};
    for(int i=-10;i<10;i++)pipe(sound(i*.072),sound((i+1)*.072),.003,M(V(2,1.19,.14),LIGHT),6);
   }
  }
 }
 F=saved;
}
