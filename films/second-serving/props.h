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
void evidence(){
 for(int j=0;j<3;j++){
    V b=jar(j);
    pipe(b,b+Y*.007,.0395,codes[j],40);
    pipe(b+Y*.007,b+Y*.11,.038,M(0x205867,GLASS),44,-1,false);
    for(int s:{-1,1}){
       V p=b+V(.029*s,.0,.0248);
       pipe(p+Y*.017,p+Y*.092,.00065,M(0xc0d3d5),5);
    }
    for(float h:{.009f,.108f,.111f})ring(b+Y*h,X,Z,.0376,.0018,silver,40);
    for(int i=0;i<(j==0?12:j==1?6:10);i++){
       V a=b+Y*(.012+.00785*i)+disk(i*4)*.0019;
       if(j<2)appleCrisp(a,i,i%2?greenSkin:redSkin);
       else for(int k=0;k<5;k++){
          auto f=pose(a+disk(i*3+k*1.26)*.019,i+k,.155);
          box(V(),V(.019+.003*sin(i+k),.005,.020),k%2?cut:meat);
          box(X*.009,V(.003,.0051,.020),k==0?greenSkin:redSkin);F=f;
       }
    }
    V l=cover(j);M col=codes[j?3-j:0];
    float loose= j==0?hold(124,124.35,215,222):j==1?hold(312,312.35,387,392):0;
    pipe(l-Y*.019,l-Y*.012,.041,col,44);
    pipe(l-Y*.012,l+Y*.014,.036,col,44,.032);
    ring(l+Y*.011,X,Z,.0324,.0015,shell,40);
    pipe(l+Y*.014,l+Y*.015,.027,shell,44);
    ring(l+Y*.015,X,Z,.018,.002,graphite,34);
    pipe(l+Y*.015,l+Y*(.0154+.009*loose),.014,loose>.65?citrus:lagoon,30,.013);
    oval(l+V(0,.016+.009*loose,.015),V(.006,.003,.007),graphite,12);
    box(l+V(0,.001,.034),V(.005,.013,.002),shell);
 }
 if(t<154.45){
    float a=ease(141,143)*.89;
    auto s=pose(chipPoint(),.1,a);
    appleCrisp(V(),12,redSkin,1-.91*ease(154,154.45));F=s;
 }
 V p=pump();
 auto f=pose(p,0,-1.04*hold(370.4,371.65,381,382.55));
 pipe(-Y*.045,-Y*.028,.025,graphite,38,.038);
 pipe(-Y*.046,-Y*.045,.016,shell,36);ring(-Y*.045,X,Z,.019,.003,sea,40);
 home::lathe({{0,-.03},{.034,-.03},{.039,-.024},{.039,.013},{.037,.025},{.033,.035},{.026,.040},{0,.040}},shell,48);
 pipe(-Y*.019,-Y*.005,.0393,blue,44);ring(-Y*.005,X,Z,.039,.001,gilt,46);
 for(int k=0;k<25;k++){V a=disk(k*TAU/25)*.0388;pipe(a+Y*.002,a+Y*.012,.00062,M(0xc9b597),5);}
 pipe(Y*.04,Y*.042,.023,graphite,44);
 M lightRing=run()>.5?(t>350&&t<380?citrus:lagoon):silver;
 ring(Y*.043,X,Z,.018,.002,lightRing,38);
 ring(Y*.043,X,Z,.008,.0013,shell,28);pipe({0,.043,-.004},{0,.043,-.012},.0016,shell);
 for(int k=0;k<5;k++)oval({(k-2)*.006,-.012,.039},{.0017,.002,.0014},run()>.5&&int(t*5)%6>=k?M(0x6affeb,LIGHT):shell,8);
 if(t>350&&t<381)oval(V(.008,-.046,.018),V(.007,.004,.005),redSkin,10);
 F=f;
}
