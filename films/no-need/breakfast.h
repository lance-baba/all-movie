void breakfast(){
 auto f=place({2.417,0,.405},Z,Y,-X);
 box({0,.436,0},{1.73,.782,.515},kOak);
 box({0,.849,0},{1.765,.048,.581},kStone);
 for(int i=0;i<4;i++)door({(i-1.5)*.43,.44,.755e-1+.185},.427,.766,sage);
 for(int i:{-1,1})for(int j:{-1,1})cylinder({.742*i,0,.198*j},.035,.065,kOak);
 landscape({.38,1.592,-.254},.98,1);
 for(int j=0;j<2;j++){
  box({-.42,1.398+.38*j,-.136},{.722,.035,.281},kOak);
  for(int s:{-1,1})box({-.42+s*.24,1.338+j*.38,-.207},{.018,.123,.13},gilt);
 }
 jars({-.68,1.416,-.11},4);
 home::planter({-.56,1.796,-.117});
 home::mug({-.304,1.796,-.095},.6, .057,0xf9bd66);
 // Espresso machine and cup
 V p(-.457,.873,0);
 box(p+Y*.022,{.351,.044,.381},ironK);
 box(p+V(0,.174,-.098),{.34,.318,.177},redK);
 box(p+Y*.341,{.353,.125,.374},redK);
 box(p+V(0,.339,.189),{.306,.088,.009},steel);
 for(int i:{-1,1})pipe(p+V(i*.104,.34,.191),p+V(i*.104,.34,.217),.024,ironK,32);
 V gauge=p+V(0,.34,.197);
 pipe(gauge,gauge+Z*.01,.038,brass,64);
 pipe(gauge+Z*.01,gauge+Z*.012,.033,porcelain,64);
 for(int i=-5;i<=5;i++){
  V u=V(sin(.42*i),cos(.42*i),0);
  pipe(gauge+Z*.013+u*.025,gauge+Z*.013+u*.03,.001,ironK);
 }
 pipe(gauge+Z*.014,gauge+V(-.016,.018,.014),.0015,redK);
 for(int s:{-1,1})ring(p+V(.104*s,.34,.213),X,Y,.024,.002,brass);
 cylinder(p+V(0,.24,.086),.049,.05,steel);
 pipe(p+V(0,.257,.093),p+V(.145,.257,.221),.014,ebony);
 for(int i=-8;i<=8;i++)box(p+V(i*.018,.046,.085),{.009,.005,.18},steel);
 home::mug(p+V(0,.05,.084),.97,.055,0xffeed8);
 home::fruitBowl({.21,.873,.031});sprig({.676,.873,-.057},.466,12,porcelain);
 F=f;
}
