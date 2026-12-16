// Build toward local +Z. Turn the same wall accessories with their mounting plane.
void shutters(float x,float h=3.36){
 grid([&](float u,float v){return V(x+(.36+.1*v)*(u-.5),.02+h*v+.007*sin(u*37),.2+.055*sin(u*39+v)+.018*sin(u*91-v));},M(0xf3efdb,LINEN),198,44);
}
void credenza(float w){
 for(int i:{-1,1})for(int j:{-1,1})cylinder({i*(w-.098),0,.25+j*.154},.026,.17,walnut);
 box({0,.346,.245},{2*w,.447,.435},ashWood);
 box({0,.346,.469},{2*w-.035,.404,.023},walnut);
 int n=w*60;
 for(int i=1;i<n;i++)box({(2.f*i/n-1)*w,.345,.489},{.027,.404,.023},ashWood);
 for(int s:{-1,1})box({.06*s,.39,.512},{.016,.109,.028},charcoal);
}
void media(){
 auto f=pose({-.18,0,3.5},PI,0);
 for(int i=-25;i<=25;i++)box({.063*i,1.54,.022},{.049,3.07,.041},M(0xbc9369,WOOD));
 box({0,1.59,.058},{2.56,1.783,.07},M(0x557774,PLASTER));
 box({0,1.573,.123},{2.076,1.195,.094},charcoal);
 panel({0,1.573,.173},X*2.028,Y*1.142,M(0x2a3843,MIRROR));
 box({0,.877,.187},{1.144,.075,.12},charcoal);
 credenza(1.492);
 for(int s:{-1,1}){
  V p(s*1.315,.78,.267);
  box(p,{.226,.42,.223},ebony);
  for(int i:{-1,1}){
   V o=p+Y*(.096*i)+Z*.113;
   pipe(o,o+Z*.01,.082,charcoal,36);
   ring(o+Z*.012,X,Y,.068,.004,brass,42);oval(o+Z*.011,{.032,.032,.014},iron,24);
  }
 }
 books({-.99,.57,.31},8,3);sprig({.85,.57,.31},.35,6,porcelain);
 sprig({2.492,0,.64},1.86,13,ashWood);
 for(float x:{2.14f,-2.17f}){
  pipe({x,1.58,.065},{x,1.98,.065},.037,copper,18);
  for(int s:{-1,1})oval({x,1.78+.238*s,.092},.084,M(V(1.4,.963,.55),LIGHT),24);
 }
 landscape({-2.928,1.78,.015},1.36,1);
 F=f;
}
void entrance(){
 auto f=pose({3.7,0,.75},-PI/2,0);
 const M sage(0x879e8f,PLASTER);
 box({0,1.77,-.072},{5.5,3.58,.144},sage);
 // Entry door and frame.
 V a(-1.666,1.193,.041);
 box(a,{1.188,2.386,.097},ashWood);trim(a+Z*.067,1.137,2.368,.068,walnut);
 for(int j=0;j<5;j++)box(a+V(0,-.91+j*.417,.051),{1.05,.006,.005},walnut);
 pipe(a+V(.429,-.17,.11),a+V(.429,-.17,.19),.024,charcoal);
 pipe(a+V(.429,-.17,.19),a+V(.269,-.17,.19),.018,charcoal);
 oval(a+V(0,.395,.091),.017,brass);
 for(int j=0;j<3;j++)box(a+V(-.542,.9*(j-1),.123),{.022,.093,.029},charcoal);
 // A working shoe bench, hooks, carry bag and wall mirror.
 for(int s:{-1,1})box({-.267+.52*s,.212,.243},{.051,.424,.419},ashWood);
 box({-.267,.104,.243},{1.02,.041,.412},ashWood);
 box({-.267,.433,.243},{1.173,.042,.433},ashWood);
 cushion({-.267,.494,.265},{.54,.049,.193},biscuit);
 int cloth=home::bind(home::Weave);
 home::slide({-.57,.125,.28},.064,0xab573c,cloth);
 home::slide({-.44,.125,.28},-.043,0xab573c,cloth);
 home::slide({-.66,.002,.681},2.97,0x416b6b,cloth);
 home::slide({-.484,.002,.739},3.48,0x416b6b,cloth);
 box({-.907,1.26,.011},{.095,.095,.02},0xf3e6cf);
 box({-.907,1.26,.024},{.068,.062,.012},0xe4d6bd);
 box({-.284,1.825,.034},{1.13,.093,.075},ashWood);
 for(int i=0;i<4;i++)pipe({-.71+i*.28,1.82,.065},{-.71+i*.28,1.88,.17},.021,walnut);
 home::tote({-.43,1.881,.147},-.06);
 auto old=place(X*1.571);credenza(.911);
 box({0,.5695,.245},{1.823,.001,.436},M(0xb88254,home::bind(home::Board)));
 pipe({0,1.664,.04},{0,1.664,.066},.61,M(0x8ca19c,MIRROR),92);
 ring({0,1.664,.072},X,Y,.615,.023,ashWood,112);
 sprig({-.545,.571,.28},.87,8,porcelain);
 home::catchall({-.164,.57,.288},.2);
 home::outlet({.774,.727,.008},{.658,.585,.231});
 books({.12,.573,.29},10,2);
 lantern({.658,.874,.29},.187,.131);
 cylinder({.658,.57,.29},.072,.171,walnut);
 F=old;F=f;
}
