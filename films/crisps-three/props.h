const M redSkin(0xdf2526,ENAMEL),greenSkin(0x91b834,ENAMEL),meat(0xffdc84),cut(0xffecbb),shadeGold(0xcf8431);
// Kitchen island in front of the gas range. A thin mat catches the peel.
void dish(V p,float r,M glaze){
 auto f=place(p,X*r,Y*r,Z*r);
 home::lathe({{0,.008},{.51,.007},{.56,.001},{.63,.002},{.65,.027},{.81,.065},{1,.142},{.998,.174},{.968,.18},{.795,.107},{.65,.069},{0,.065}},glaze,78);
 ring(Y*.178,X,Z,.975,.012,gilt,68);ring(Y*.101,X,Z,.779,.006,blue,68);
 F=f;
}
void counter(){
 for(int j:{-1,1})for(int k:{-1,1})box({.66*j,-.46,.265*k},{.072,.92,.072},kOak);
 box(-Y*.071,{1.56,.094,.59},walnut);
 box(-Y*.029,{1.667,.058,.699},M(0xbc8757,OAK));
 box({0,-.032,.349},{1.662,.009,.003},gilt);
 for(int i=-4;i<=4;i++)box({0,.0004,.081*i},{1.65,.00035,.00049},M(0x794130));
 auto q=pose({-.565,0,.08},-.19,0);
 for(int i=0;i<18;i++)for(int k=0;k<25;k++){
  int z=(i%4>1)+(k%4>1);box({-.105+.012*i,.003,-.153+.012*k},{.0121,.006,.0121},M(z==2?0x207789:z?0x95b5ab:0xfbe7bd,LINEN));
 }
 for(int k=-12;k<=11;k++)pipe({k*.009,.003,.136},{k*.009,.002,.153+.006*sin(1.3*k)},.0013,ivory,6);
 F=q;
 dish({-.59,.007,.075},.112,blue);
 for(int j=0;j<3;j++){
   V a(-.58+.041*cos(j*2.1),.064,.075+.046*sin(j*2.1));
   oval(a,V(.043,.043,.043),j==0?greenSkin:redSkin,24,.028);pipe(a+Y*.036,a+V(.006,.054,.004),.002,oak);
 }
 auto f=pose({.613,.001,.05},.26,0);
 dish({.0,0,.0},.117,M(0xfae8cb,ENAMEL));
 home::lathe({{.0,.008},{.046,.008},{.048,.014},{.053,.107},{.049,.108},{.047,.014},{0,.014}},blue,42);
 pipe(Y*.085,Y*.087,.048,M(0x411c13),30);ring(Y*.105,X,Z,.051,.002,brass,40);
 ring({.054,.064,0},X,Y,.028,.006,blue,32);
 F=f;
}
const M citrus(0xffb323,ENAMEL),lagoon(0x0c9878,ENAMEL),cranberry(0xc83237,ENAMEL),shell(0xffefcd,ENAMEL),graphite(0x162937);
const M codes[]={cranberry,citrus,lagoon};
void appleCrisp(V pos,int j,M rind,float scale=1){
 auto f=place(pos,X*scale,Y*scale,Z*scale);
 for(int k=0;k<30;k++){
    auto pt=[&](int i,float r){float u=i*TAU/30;
      return disk(u)*r*(1+.046*sin(u*5+.39*j)+.035*cos(3*u)) +Y*(.0012*cos(u*4+.83*j));};
    V a=pt(k,.007),b=pt(k+1,.007),c=pt(k+1,.032),d=pt(k,.032),h=Y*.0045;
    quad(a,b,c,d,meat);quad(a+h,b+h,c+h,d+h,cut);quad(a,b,b+h,a+h,shadeGold);quad(c,d,d+h,c+h,rind);
    quad(c+h,d+h,pt(k,.0307)+h,pt(k+1,.0307)+h,rind);
 }F=f;
}
void basket(V p,float scale,bool remote){
 auto f=place(p,X*scale,Y*scale,Z*scale);
 M wicker(0xc48647,WOOD),darkW(0x9a5e29,WOOD);
 for(int i=0;i<12;i++){
   float w=.21+.00145*i;
   for(int j:{-1,1}){
     box(V(0,.01+i*.014,j*.132),V(w*2,.0137,.011),i%3?wicker:darkW);
     box(V(j*w,.01+i*.014,0),V(.012,.0137,.27),i%3?wicker:darkW);
   }
 }
 for(int j:{-1,1})for(int n=-4;n<=4;n++){
   pipe(V(.047*n,.006,j*.136),V(.05*n,.17,j*.136),.004,wicker);
 }
 for(int side:{-1,1}){
   for(int i=0;i<26;i++){
     auto pt=[&](float u){return V(.185*cos(PI*u/26),.138+.236*sin(PI*u/26),side*(.128-.072*sin(PI*u/26)));};
     pipe(pt(i),pt(i+1),.008,darkW,9,.008,false);
   }
 }
 for(int i=0;i<11;i++)for(int j=0;j<7;j++)
   box({-.2+.04*i,.147+.004*cos(.74*i+j*.32),-.115+.038*j},{.041,.016,.039},M(i%2==0&&j%2==0?0x9f3325:(i+j)%2?0xe39471:0xfceed4,LINEN));
 pipe({-.23,.2,-.078},{.218,.2,-.078},.057,lagoon,34);
 for(int s:{-1,1})pipe({-.036+s*.125,.2,-.078},{-.016+s*.125,.2,-.078},.06,flour,34);
 if(remote){
   auto r=pose(V(-.035,.164,.046),-.18,-.12);
   home::remote(V(),1.39);F=r;
 }
 F=f;
}
#include "mix/wave.h"
V phone(){
 if(!lounge)return origin+V(.326,.006,.212);
 return V(-.019,.502,-1.154);
}
void handset(){
 auto f=pose(phone(),lounge?-.34:.21,0);
 auto rect=[&](float ht,float w,float d,float r,M m){
   box({0,ht,0},{w-2*r,.003,d},m);box({0,ht,0},{w,.003,d-2*r},m);
   for(int i:{-1,1})for(int j:{-1,1})cylinder({i*(w*.5f-r),ht-.0015f,j*(d*.5f-r)},r,.003,m);
 };
 rect(-.001,.082,.171,.012,ironK);rect(.002,.081,.17,.012,lapis);
 bool on=night||windowT(54.74,55.12,76.36,76.77)+windowT(146,146.86,152.9,153.2)+windowT(164.6,165,175,175.23)>.5;
 rect(.005,.075,.161,.009,on?M(0x102339,LIGHT):charcoal);
 if(on){
    M c(night?0xff6348:0x78eace,LIGHT),iv(0xfaf5dc,LIGHT);
    cylinder({0,.007,-.073},.0022,.001,ironK);
    auto v=pose({0,.007,0},PI/2,0);
    // Match the three audio cues, including the continuation after the pause.
    float sec=now>=163?15.73+max(0.f,now-165.19f):now>=145?11.35+clamp(now-147.47f,0.f,4.38f):clamp(now-55.98f,0.f,14.74f);
    for(int k=-32;k<=32;k++){
       float x=.013f-k*.00134f,ts=sec+.057*k;
       int at=int(roundf(ts*100.f));
       float env=0;
       for(int r=at-2;r<=at+2;r++)if(r>=0&&r<int(sizeof(phoneRMS)/sizeof(float)))env=max(env,phoneRMS[r]);
       float h=.0018+.032*env;
       box({x,.0006,0},{.0010,.0012,h},k<=0?c:M(0x7795a8,LIGHT));
    }
    box({.013,.0016,0},{.0008,.0013,.042},iv);
    box({0,.0007,.024},{.129,.001,.0007},M(0x457589,LIGHT));
    cylinder({.063-.126*sat(sec/25.f),.0016,.024},.0019,.0008,c);
    F=v;
    if(night)cylinder({0,.007,.054},.008,.0008,c);
    else if(now<55.98||(now>70.72&&now<147.47)||(now>151.85&&now<165.19)){
       for(int k=0;k<9;k++)box({-.004+k*.001,.008,.054},{.0013,.001,.012-.0013*k},iv);
    }else for(int k:{-1,1})box({k*.0025,.008,.054},{.003,.001,.011},iv);
    ring({0,.008,.054},X,Z,.012,.00065,iv,32);
 }
 F=f;
}
void basin(){
 // Keep the bowl nearest the tap off-centre. Water splashes over the glaze.
 for(int j=0;j<6;j++){
   V p(-2.166,.713+.032*j,.279);
   auto f=pose(p,.31*j,j*.009);
   M glaze=j==4?M(0x488684,ENAMEL):M(0xfff2d9,ENAMEL);
   home::lathe({{0,.003},{.042,.002},{.046,.007},{.046,.012},{.063,.021},
        {.082,.046},{.092,.072},{.092,.077},{.088,.078},{.084,.067},{.069,.038},{.045,.021},{0,.015}},glaze,72);
   ring(Y*.072,X,Z,.092,.0017,j==4?gilt:blue,60);
   ring(Y*.026,X,Z,.064,.0013,j==4?gilt:blue,60);
   F=f;
 }
 V tap(-2.187,1.09,.348);
 float flow=E(178.85,179.14);
 if(flow>0){
    V q=tap-Y*.15*flow;
    pipe(tap,q,.006,M(0x93dffe,GLASS),18,.0046);
    for(int j=0;j<14;j++){
       float x=fmod(3.07*now+j*.421,1.);
       oval(q+disk(j*2.4)*(.041*x)+Y*(.026*4*x*(1-x)),{.0014,.002,.0015},M(0xcef7ff,GLASS),9);
    }
    pipe(tap+X*.003,q+X*.003,.0013,ivory);
 }
}
void evidence(){
 if(cue("Dish")){basin();return;}
 if(lounge||now>=96)handset();
 if(lounge&&!night&&t<115.95)return;
 if(!lounge||cue("Shut")||cue("Accomplice")||cue("Whisper"))
 for(int j=night?1:0;j<2;j++){
    V b=jar(j);
    pipe(b,b+Y*.007,.0395,codes[j],40);
    pipe(b+Y*.007,b+Y*.11,.038,M(0x205867,GLASS),44,-1,false);
    for(int s:{-1,1}){
       V p=b+V(.029*s,.0,.0248);
       pipe(p+Y*.017,p+Y*.092,.00065,M(0xc0d3d5),5);
    }
    for(float h:{.009f,.108f,.111f})ring(b+Y*h,X,Z,.0376,.0018,silver,40);
    int count=j==0?12:cue("Shut")?10:6;
    for(int i=0;i<count;i++){
       V a=b+Y*(.012+.00785*i)+disk(i*4)*.0019;
       appleCrisp(a,i,i%2?greenSkin:redSkin);
    }
    V l=cover(j);M col=j?lagoon:cranberry;
    float loose=cue("Shut")?1.f:j==0?1-S(210,215.6):0;
    pipe(l-Y*.019,l-Y*.012,.041,col,44);
    pipe(l-Y*.012,l+Y*.014,.036,col,44,.032);
    ring(l+Y*.011,X,Z,.0324,.0015,shell,40);
    pipe(l+Y*.014,l+Y*.015,.027,shell,44);
    ring(l+Y*.015,X,Z,.018,.002,graphite,34);
    pipe(l+Y*.015,l+Y*(.0154+.009*loose),.014,loose>.65?citrus:lagoon,30,.013);
    oval(l+V(0,.016+.009*loose,.015),V(.006,.003,.007),graphite,12);
    box(l+V(0,.001,.034),V(.005,.013,.002),shell);
 }
 if(cue("Bite")&&t<3.12){
    float q=t<18?S(2.62,3.12):S(274.25,274.75);
    auto s=pose(chipPoint(),.3,1.06);
    appleCrisp(V(),12,redSkin,1-.88*q);F=s;
 }
 if((!lounge&&now<96)||night)return;
 V p=pump();
 auto f=pose(p,0,flipPump());
 pipe(-Y*.045,-Y*.028,.025,graphite,38,.038);
 pipe(-Y*.046,-Y*.045,.016,shell,36);ring(-Y*.045,X,Z,.019,.003,sea,40);
 home::lathe({{0,-.03},{.034,-.03},{.039,-.024},{.039,.013},{.037,.025},{.033,.035},{.026,.040},{0,.040}},shell,48);
 pipe(-Y*.019,-Y*.005,.0393,blue,44);ring(-Y*.005,X,Z,.039,.001,gilt,46);
 for(int k=0;k<25;k++){V a=disk(k*TAU/25)*.0388;pipe(a+Y*.002,a+Y*.012,.00062,M(0xc9b597),5);}
 pipe(Y*.04,Y*.042,.023,graphite,44);
 M lightRing=run()>.5?(t>173&&t<193?citrus:lagoon):silver;
 ring(Y*.043,X,Z,.018,.002,lightRing,38);
 ring(Y*.043,X,Z,.008,.0013,shell,28);pipe({0,.043,-.004},{0,.043,-.012},.0016,shell);
 for(int k=0;k<5;k++)oval({(k-2)*.006,-.012,.039},{.0017,.002,.0014},run()>.5&&int(t*5)%6>=k?M(0x6affeb,LIGHT):shell,8);
 if(!lounge&&t<200.76){
    // A small curl of apple peel bridges the lip. Slide under the fingertip
    // first, then let gravity carry it straight down in world space.
    float sweep=S(199.95,200.32),drop=sat((t-200.26f)/.51f);
    float q=flipPump(),dy=-.015*sweep-.114*drop*drop,dz=.006*sweep+.009*drop;
    V base=V(.008,-.047,.018)+V(-.015*sweep-.006*drop,dy*cos(q)+dz*sin(q),dz*cos(q)-dy*sin(q));
    auto edge=[&](int i,float edge){
       float f=i/12.f,d=f*2-1;
       return base+V(.0088*d,-.0022*(1-d*d)-.0014*sin(f*4.9f),
                    -.0039*d+.0039*edge*(1-.65*d*d)+.0013*sin(4.12*f));
    };
    for(int k=0;k<12;k++){
        V a=edge(k,-1),b=edge(k+1,-1),c=edge(k+1,1),d=edge(k,1),m=Y*.0017;
        quad(a,b,c,d,redSkin);quad(a+m,b+m,c+m,d+m,meat);quad(d,c,c+m,d+m,redSkin);
        quad(a,b,b+m,a+m,cut);
    }
 }
 F=f;
}
