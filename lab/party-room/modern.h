// Fixed furnishings. All lengths are metres.
const M ashWood(0xc18e62,WOOD), biscuit(0xdbcbb8,LINEN), seafoam(0x77a69e,LINEN);
const int partyTone[]={0xf56a46,0xfbb72c,0x38988a,0xf6a09b,0xffe6bc};
void cushion(V p,V d,M m){
 auto sp=[](float x){return copysignf(powf(abs(x),.31),x);};
 grid([&](float u,float v){
  float a=u*TAU,b=(v-.5)*PI,r=sp(cosf(b));
  return p+V(sp(sin(a))*d.x*r,sp(sin(b))*d.y,sp(cos(a))*d.z*r);
 },m,64,36);
}
void parcel(V p,float s,int k){
 auto back=pose(p,k*.32,0);
 M paper(partyTone[k%5]),bow(k%2?0xffeaba:0xff9973,SATIN);
 box(Y*(s*.46),V(1,.92,.92)*s,paper);
 box(Y*(s*.89),V(1.04,.12,.96)*s,paper.scale(1.16));
 for(int j=0;j<2;j++){
 box(Y*(s*.48),(j?V(1.05,.96,.1):V(.105,.96,.97))*s,bow);
 V p=Y*(s*.98);
 ring(p+X*((j?1:-1)*.11*s)+Y*(.057*s),X,Y,.096*s,.019*s,bow,30);
 }
 F=back;
}
void modern(){
 // Soft folds at the edge of the picture window.
 for(float x:{-3.22f,-.44f}){
  grid([&](float u,float v){return V(x+(.32+.08*v)*(u-.5),.02+3.37*v+.008*sin(33*u),-1.79+.045*sin(u*31+.8*v)+.015*cos(u*61-v));},M(0xe9f1f2,LINEN),136,38);
 }
 for(int j=0;j<2;j++){
 V p(-.89+1.23*j,.137,-1.37);
 for(int s:{-1,1})pipe(p+X*(s*.47)-Y*.135+Z*.31,p+X*(s*.47)+Z*.3,.034,ashWood);
 cushion(p+Y*.2,{.632,.167,.425},seafoam);
 cushion(p+Y*.534-Z*.287,{.631,.343,.139},seafoam);
 }
 for(int s:{-1,1}){
 cushion({-.27+1.22*s,.49,-1.35},{.105,.271,.441},seafoam);
 auto f=pose({-.27+.86*s,.677,-1.213},-.18*s,-.16,-.21*s);
 cushion({},{.232,.245,.095},M(s<0?0xf6c44c:0xff906b,LINEN));F=f;
 }
 for(int i=0;i<18;i++){
   box({-.298+.039*i,.76,-1.977},{.031,1.52,.04},M(0xe0efec,PLASTER));
 }
 // Floating oak shelves, a stoneware vase, books and a trailing plant.
 for(int j=0;j<2;j++){
  float y=1.21+.68*j;
  box({1.56,y,-1.85},{1.69,.048,.285},ashWood);
  for(int i=0;i<6;i++){
   float h=.19+.056*sin(8*i+j);
   V p(.84+.053*i+.44*j,y+.024+h*.5,-1.846);
   box(p,{.05,h,.18},partyTone[(i+2*j)%5]);box(p+Z*.091-Y*(h*.21),{.045,.012,.002},ivory);
  }
  V p(1.62-.67*j,y+.024,-1.838);
  oval(p+Y*.094,{.115,.107,.11},j?ivory:0xb55830,32);
  pipe(p+Y*.119,p+Y*.214,.074,ivory,38,.061);
  for(int i=0;i<6;i++){
   V o=p+Y*.18,a=turn(i*2.41)*(.09+.03*sin(i))+Y*(.215+.083*sin(i*2));
   pipe(o,o+a,.0023,0x42572b);
   for(int b=1;b<=6;b++){
    float h=.29+b*.114;
    V c=o+a*h;
    V u=turn(i*2.41+b*2.79),w=u.cross(Y);
    grid([&](float f,float g){
     return c+u*(.077*f)+Y*(.033*f+.014*sin(f*PI))+w*((g-.5)*.054*sin(PI*f));},(i+b)%2?0x416e42:0x719348,12,4);
   }
  }
 }
 V planter(-1.72,0,-1.14);
 pipe(planter,planter+Y*.48,.176,biscuit,48,.25);
 for(int i=0;i<18;i++)leafBranch(planter+Y*.46,i*2.4,.49+.17*sin(i),1.08+.44*cos(i*4.35));
 // Framed, abstract sun and landscape prints.
 for(int j:{1}){
  V c(-.032+1.38*j,1.73+.72*j,-1.964);
  box(c,{.537,.705,.032},ivory);trim(c+Z*.02,.54,.71,.022,ashWood);
  oval(c+V(.064,.084,.024),{.112,.112,.004},0xf9a244,40);
  for(int k=0;k<2;k++)grid([&](float u,float v){return c+V(.437*(u-.5),-.29+v*(.254-.085*k+.057*sin(5*u+k*2)),.03+.004*k);},k?0x247474:0xe3845f,48,2);
 }
 // A sagging cord with cut-paper pennants.
 for(int i=-11;i<11;i++){
  auto knot=[](float x){return V(x,2.83+.11*x*x,-1.394);};
  V a=knot(.255*i),b=knot(.255*(i+1));
  pipe(a,b,.005,walnut);
  tri(mix(a,b,.06),mix(a,b,.94),(a+b)*.5-Y*.256+Z*.042,partyTone[(i+11)%5]);
 }
 // Woven rug, small presents and floor confetti.
 pipe({0,.001,.09},{0,.013,.09},1.24,biscuit,112);
 for(int i=0;i<5;i++)ring({0,.013,.09},X,Z,1.14+i*.014,.005,i==1?0xe99468:0xcb9463,120);
 parcel({-.61,.014,.367},.264,2);parcel({-.456,.014,.59},.174,0);
 parcel({.562,.014,.417},.241,1);parcel({.42,.014,.58},.15,3);
 for(int i=0;i<72;i++){
  auto f=pose({R(-.93,.93),.015,R(.28,1.23)},R(0,6),0);
  box({},{.013,.001,.033},partyTone[i%5]);F=f;
 }
}
void room(bool){
 eye={.45,1.18,4.35};target={.005,1.047,-1.1};fov=62;sun=V(-.52,.59,-1).unit();exposure=1.23;
 box({0,-.055,1},{8,.075,7},ashWood);
 for(int i=0;i<44;i++)for(int j=-3;j<3;j++)box({1.54*j+(i%3)*.51,-.014,-2+i*.165},{1.539,.028,.164},M(0xe6b782,WOOD).scale(R(.89,1.13)));
 box({0,3.58,1},{8,.14,7},creamWall);
 box({0,1.7,5},{8,4,.1},creamWall);
 for(int i:{-1,1})box({i*3.8,1.7,i==1?1.5:-1.2},{.2,3.6,i==1?7.3:1.9},creamWall);
 box({1.72,1.75,-2.08},{4.1,3.5,.16},M(0xe0efec,PLASTER));
 box({-3.56,1.75,-2.08},{.48,3.5,.16},creamWall);
 box({-1.825,3.39,-2.08},{2.99,.26,.16},creamWall);
 panel({-1.825,1.63,-2.08},X*2.99,Y*3.26,{0x4a5361,GLASS});
 for(float x:{-3.32f,-2.32f,-1.32f,-.33f})box({x,1.63,-2},{.036,3.26,.095},0x615c4b);
 box({-1.82,2.63,-2},{3,.041,.094},0x615c4b);
