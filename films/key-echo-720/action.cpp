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
 V offset=V(.287,.245,.082)*lift;
 home::bindings[slot].frame.o=rest+offset;
 for(auto&v:yellow)sets[0].tri[v.index]={v.rest.a+offset,v.rest.b+offset,v.rest.c+offset};
 auto old=place(rest-Y*.677);
 V p=V(0,.677,0)+offset;
 if(t<2.5){
  V a=p+V(.17,.087,0);
  supportedHand(a+V(.136,.026,.092),a+Z*.058,-X,Y);
  pipe(a+V(.14,.024,.092),a+V(.46,.128,.45),.038,suit,28,.074);
  V hand(-.231+.31*span(.6,1.25,1.43,2.07),.515,.182-.253*lift);
  auto tmp=pose(hand,-.61,0);
  supportedHand({-.126,.005,.093},{},X,Y);
  pipe({-.126,.005,.093},{-.469,-.05,.29},.038,suit,28,.068);
  F=tmp;
 }
 F=old;
}
float walk(){return -.405+.71*ramp(5.61,6.51)-.59*ramp(6.84,7.79);}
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
 auto saved=pose(girl?V(.369,-.071,.59):V(walk(),.029*abs(sin((t-5.61)*7))*span(5.58,5.8,7.63,7.82),.61),girl?-.29f:0,0);
 speech=amp;
 actor(girl?2:0);
 M cloth=girl?knit:jacket;
 for(int s:{-1,1}){
  float u=s;
  float stride=girl?0:span(5.53,5.82,7.62,7.92)*sin((t-5.61)*7)*u;
  form({{u*.101,.91,0},{u*.105,.758,.02},{u*(.104+.117*stride),.49,.051+.043*stride},{u*(.126+.183*stride),.054,0}},{.098,.094,.078,.064},lapel,X,1,24,28);
  oval({u*(.126+.183*stride),.05,.06},{.079,.049,.14},iron,22);
  oval({u*(girl?.157:.181),1.396,.012},{girl?.065:.074,.077,.076},cloth,32);
  if(girl||s<0){
   if(!girl&&t>=9&&t<11){
    float tap=span(9.67,10.03,10.41,10.81);
    float depth=.059*beat(10.04,.067)+.059*beat(10.36,.067);
    V palm=mix(V(-.23,.823,.15),V(-.128,1.008,.225-depth),tap);
    V joint=palm+V(-.065,.035,-.018);
    form({{-.17,1.43,0},{-.246,1.35,.004},{-.305,1.126,.04},joint},{.053,.07,.06,.041},cloth,X,.95,30,35,.004);
    oval(palm,{.067,.044,.025},skin,26);
    for(int j=0;j<4;j++){V a=palm+V(.032,-.028+.017*j,0);pipe(a,a+V(.065-.004*abs(2-j),-.016,.001),.009,skin,14,.007);}
    oval(palm+V(.016,.041,0),{.035,.013,.015},skin,18);continue;
   }
   V wrist(.231*u+.04*stride,.88,.131+.096*stride);
   form({{u*(girl?.142:.17),1.43,0},{u*(girl?.19:.234),1.35,0},{u*(girl?.207:.255),1.16,.021},wrist},{.053,.07,.06,.041},cloth,X,.95,30,35,.004);
   oval(wrist-Y*.035,{.032,.052,.022},skin,26);
   for(int j=0;j<4;j++){
    V knuckle=wrist+V(.015*(j-1.5),-.071,0);
    pipe(knuckle,knuckle+V(-.009*u,-.058+.009*abs(j-1),-.011),.009,skin,12,.007);
   }
  }
 }
 if(!girl){
  float up=rise(),reach=ramp(10.61,11.38);
  float seek=span(10.65,11.16,11.18,11.41);
  V grip(.226-.115*reach+.063*span(5.31,5.62,7.62,8.15)*sin(7*(t-5.61))+.036*up,.895+.116*reach+.045*beat(6.69,.32)+.398*up+.125*seek,.20-.075*reach+.15*up+.069*seek+.055*span(11.58,11.99,12.08,12.69));
  grip=grip+Y*(.045*span(13.32,13.74,14.18,14.69));
  V wrist=grip+V(.105,.05,-.022);
  form({{.17,1.427,0},{.225,1.366,0},{.284+.080*up,1.142+.105*up,.061},wrist},{.052,.068,.06,.041},cloth,X,.93,35,50,.003);
  form({wrist+V(.041,.033,-.019),wrist+V(.023,.015,-.009),wrist+V(-.009,-.004,.003)},{.045,.043,.036},welt,X,.96,22,18);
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
  if(t>=11.4)keys(grip);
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
  if(t>5.25&&t<9.39){
   float k=fmod(t-5.25,.8);
   if(k<.39)for(int j=0;j<2;j++){
    auto sound=[&](float a){return V(.148,1.038,.189)+V(cos(a),sin(a),0)*(.055+.024*j+.065*k);};
    for(int i=-10;i<10;i++)pipe(sound(i*.072),sound((i+1)*.072),.003,M(V(2,1.19,.14),LIGHT),6);
   }
  }
 }
 F=saved;
}
