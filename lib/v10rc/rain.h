// Shop depth points into the building. Sign light is visible to reflections.
void shop(int j,int s,float z){
 V tint[]={V(7,.26,.073),V(.23,3.4,3.95),V(4.3,2.22,.61),V(6,.62,.18)};
 int choice=(j+13+3*s)%4;
 V c=tint[choice];
 Frame old=place({s*5.1f,.156,z},Z*s,Y,X*(-s));
 box({0,7.27,-2.72},{5.3,14.54,5.4},M(0x958e81,PLASTER));
 for(int i=0;i<4;i++){
  float y=5.4+2.92*i;
  for(int h:{-1,1}){
   V p(h*1.19,y,.02);
   box(p,{2.18,1.66,.22},coal);
   for(int l=-1;l<2;l++){
    V v=p+X*(.685*l)+Z*.12;
    M m(0x141d26,MIRROR);
    if(R()<.29)m=M((R()<.5?V(.96,.65,.34):V(.31,.71,.84))*R(.21,1.34),LIGHT);
    panel(v,X*.637,Y*1.49,m);
    box(v+Z*.036+Y*.346,{.68,.026,.073},iron);
   }
   box(p-Y*.88+Z*.21,{2.36,.092,.53},cement);
   if(R()<.54){
    V q=p-Y*.65+Z*.35;
    box(q,{.78,.47,.46},tile);
    pipe(q+Z*.226,q+Z*.249,.189,coal,24);
    for(int k=-4;k<5;k++)box(q+Z*.257+Y*(k*.041),{.45,.013,.014},iron);
    rope(q+X*.35,q+X*.61-Z*.3,-Y*.43,.027,coal);
   }
  }
  pipe({2.418,y-2,.252},{2.418,y+1,.252},.073,oxide);
 }
 for(float x:{-2.49f,2.49f})box({x,1.83,.18},{.28,3.66,.57},cement);
 box({0,1.33,.066},{4.76,2.66,.11},coal);
 if((j+s+5)%3){
  for(int i=0;i<6;i++){
   float x=-1.95+.78*i;
   V color=V(1.82,.881,.353)*R(.32,1.32);
   if(choice==1)color=V(.578,1.28,1.53);
   color=color*R(.023,.669);
   box({x-.369f,1.41,.34},{.052,2.08,.098},painted);
   if(i%2==1)box({x,2.034,.384},{.72,R(.34,.92),.04},coal);
   box({x,1.57,.136},{.737,1.93,.013},M(color,LIGHT));
   for(int k=0;k<4;k++){
    float y=1.02+k*.338;
    box({x,y,.2},{.762,.033,.191},iron);
    for(int u=0;u<6;u++){if(R()<.32)continue;
     float h=R(.087,.289);
     box({x-.318f+u*.124f,y+h*.5f,.18},{R(.07,.12),h,.079},coal.scale(R(.19,2.24)));
    }
   }
  }
  box({0,.43,.31},{4.67,.84,.6},M(0x64594a,ASH));
 }else for(int i=0;i<29;i++)box({0,.048+i*.09,.162},{4.6,.071,.064},shutter);
 box({0,3.28,.24},{5.15,.965,.47},iron);
 box({0,3.28,.49},{4.97,.876,.043},M(c*((j+s+5)%3==0?.009:.26),LIGHT));
 int ids[]={30,32,34,39,45,47,51,38};
 label(ids[(j+18+s)%8],{0,3.29,.52},R(2.55,3.82),.581,coal);
 M fabric=choice==1?blue:choice==2?coal:paint.scale(.31);
 box3({0,2.539,.933},X*5.12,Y*.07,Z*1.69-Y*.39,fabric);
 for(int i=0;i<16;i++)box({-2.4f+.321f*i,2.28,1.74},{.328,.195,.054},choice&&i%3==0?shutter:fabric);
 pipe({-2.55,2.14,1.69},{2.55,2.14,1.69},.026,M(V(2.1,1.6,1.03)*R(.03,1.2),LIGHT));
 if(j>=-4){
  lamp({0,2.01,1.76},c*.87+V(1.41,.67,.32),{0,-1,.48},-.04,.14);
  if(j%2==0){
   lamp({1.79,3.74,1.81},c*1.41,{0,-.8,.36},-.26,.188);
  }
 }
 if((j+s)%3&&j!=1){
  float w=R(1.48,2.69),top=R(4.27,6.49);
  for(int v:{-1,1})beam({1.71,top+v*.442f,.12},{1.71,top+v*.442f,w+.36f},.057,.064,iron);
  box({1.71,top,.61f+w*.5f},{.232,1.118,w+.116f},coal);
  box({1.71,top,.61f+w*.5f},{.25,.98,w},M(tint[(choice+2)%4]*.46,LIGHT));
  panel({1.71f+s*.132f,top,.61f+w*.5f},Z*(-s*w*.86f),Y*.649,{coal.c,TYPE+(s<0?ids[(j+17+s)%8]:52+(j+7)%7)});
 }
 for(int i=0;i<3;i++){
  V a(-2.64,4.15+i*.158,.82),b(2.66,a.y,.82);
  rope(a,b,-Y*R(.07,.49),.021,coal,18);
 }
 for(int i=0;i<(j%2?2:0);i++){
  float x=R(-2.3,2.3),h=R(.24,.84);
  box({x,h*.5,.89},{.48,h,.58},M(0x604337,WOOD));
 }
 // Awning brackets, vertical drains, louvers, pavement planters.
 for(int t:{-1,1}){
  V p(t*2.35,0,1.64);
  pipe(p,p+Y*2.39,.032,metal);
  beam(p+Y*1.56,p+Y*2.44-Z*.73,.037,.041,iron);
 }
 if((j+s)%3==0)for(int i=0;i<14;i++){
  V p(-2.32+i*.358f,1.28,1.08);
  box(p,{.03,2.56,.041},iron);
  for(int r=0;r<6;r++)beam(p+V(0,r*.413f-1.21,0),p+V(.358f,r*.413f-.81,0),.009,.013,iron);
 }
 if(j!=0){
  unsigned keep=seed;
  V p(-1.88,0,1.36);
  pipe(p,p+Y*.389,.207,blue,18,.27);
  for(int i=0;i<88;i++){
   V dir=disk(R(0,TAU)),a=p+Y*.34+dir*R(.02,.2),b=a+Y*R(.26,.82)+dir*R(.15,.53);
   V mid=(a+b)*.5+Y*.119;
   M leaf(0x477245,LEAF);
   V w=dir.cross(Y)*.05;
   tri(a,mid-w,mid+w,leaf);tri(mid-w,b,mid+w,leaf);
  }
  seed=keep;
 }
 for(int i=0;i<5;i++){
  V a(2.37,2.72+i*.54,.55),b(2.14,R(.01,1.41),.37);
  rope(a,b,V(R(-.55,.37),-.27,.13),.022,coal,12);
 }
 if(j==0 && s==1){
  for(int i=0;i<5;i++){
   V a(-2.04+i*.964,1.94+.051*sin(i*1.63),1.82);
   oval(a,{.167,.227,.167},M(V(1.66,.067,.017),LIGHT),18);
   for(int m=-3;m<=3;m++)ring(a+Y*(m*.055),X,Z,.167*sqrtf(1-sq(m*.055/.227))+.001,.004,oxide,18);
   pipe(a-Y*.243,a-Y*.202,.081,coal);
   pipe(a+Y*.217,a+Y*.436,.012,coal);
  }
 }
 for(int i=0;i<(j%2==0?2:0);i++){
  float z=R(1.1,1.47);V p(-2+i*.22,0,z);
  float r=R(.74,1.09);box(p+Y*(r*.28),{.26,r*.56,.28},blue);for(int k=0;k<4;k++)box(p+Y*(r*.128*(k+1)),{.28,.012,.3},coal);
  box(p+Y*(r*.56),{.28,.025,.32},iron);
 }
 F=old;
}
void taxi(V pos,float angle){
 Frame old=place(pos,disk(angle),Y,disk(angle).cross(Y));
 M body(0x778692,CHASSIS),win(0x30383b,MIRROR);
 M black(0x161d24,PLAIN),rubber(0x131316,ASH),tail(V(13,.058,.009),LIGHT);
 // Sections along Z, rounded transverse shoulders and chamfered corners.
 V prev[2][3];
 for(int i=0;i<=108;i++){
  float u=i/108.f,z=-4.65+u*4.65;
  float w=.946-.189*powf(abs(2*u-1),13);
  float y=1.032-.296*powf(1-u,4)-.048*u+.056*sin(u*2.6);
  for(int s:{-1,1}){
   int k=(s+1)/2;
   V a(s*w*.96,.216,z),b(s*(w+.013),.761-.06*powf(1-u,6),z),d(s*w*.982,y,z);
   if(i){
    quad(a,b,prev[k][1],prev[k][0],body);
    quad(b,d,prev[k][2],prev[k][1],body);
    if(s==1)quad(d,V(-d.x,d.y,z),V(-prev[1][2].x,prev[1][2].y,prev[1][2].z),prev[1][2],body);
   }
   prev[k][0]=a;prev[k][1]=b;prev[k][2]=d;
  }
 }
 box({0,.586,-.38},{1.71,.73,.776},body);
 box({0,.343,-.10},{1.66,.176,.292},black);
 for(int j=0;j<38;j++){
  float y=.201+j*.0103;
  box({0,y,-.108},{1.72-.16*sq((y-.45)/.25),.012,.336+.08*sinf(PI*j/38)},j<10?black:body);
 }
 box({0,.522,.108},{1.6,.018,.026},chrome);
 box({0,.936,.039},{1.65,.028,.092},black);
 box({0,.751,.056},{1.38,.013,.022},chrome);
 for(float x:{-.64f,.64f})box({x,.422,.108},{.217,.018,.017},M(V(2.43,.03,.003),LIGHT));
 for(int j=0;j<12;j++)beam({-.63,.988f+j*.034f,-.509f-j*.068f},{.63,.988f+j*.034f,-.509f-j*.068f},.004,.004,black);
 box({0,1.003,-.46},{.417,.029,.07},M(V(7,.081,.006),LIGHT));
 for(int s:{-1,1}){
  for(float z:{-.912f,-3.691f}){
   V a(s*.968,.334,z);
   pipe(a-X*.116,a+X*.116,.329,rubber,40);
   pipe(a+X*(s*.111),a+X*(s*.122),.223,metal,36);
   pipe(a+X*(s*.122),a+X*(s*.124),.201,black,32);
   for(int i=0;i<10;i++){
    float t=TAU*i/10;
    V o=a+X*(s*.127);
    beam(o,o+(Y*cosf(t)+Z*sinf(t))*.207,.033,.035,metal);
   }
  }
  V pts[]={{s*.852f,.971,-.514},{s*.681f,1.416,-1.404},{s*.672f,1.414,-2.657},{s*.849f,.966,-3.465}};
  quad(pts[0],pts[1],pts[2],pts[3],win);
  for(int k=0;k<4;k++)pipe(pts[k],pts[(k+1)%4],.032,body);
  for(float z:{-1.45f,-2.366f})beam({s*.885f,1,z-.13f},{s*.684f,1.403,z},.076,.087,black);
  for(float z:{-1.4f,-2.53f})box({s*.966,.87,z},{.039,.038,.174},chrome);
  oval({s*1.001,1.06,-3},{.131,.071,.089},body,18);
  box({s*.567,.816,.027},{.513,.15,.096},black);
  for(int h:{-1,1})box({s*.566,.816+.044*h,.081},{.471,.026,.013},tail);
  for(int l=0;l<8;l++)box({s*(.653+.022*l),.82,.079},{.013,.084,.016},tail);
  lamp({s*.646,.766,.161},{3.87,.09,.014},Z,-.32,.072);
  pipe({s*.531,.262,.01},{s*.531,.262,.119},.053,chrome,24);
  pipe({s*.531,.262,.12},{s*.531,.262,.123},.046,black,24);
  for(float z:{-1.856f,-3.276f})beam({s*.952,.85,z},{s*.945,.255,z},.014,.012,black);
 }
 panel({0,1.203,-.96},X*1.496,Y*.447-Z*.89,win);
 panel({0,1.204,-3.048},X*1.496,Y*.452+Z*.81,win);
 for(int s:{-1,1}){
  pipe({s*.677,1.416,-1.431},{s*.675,1.415,-2.711},.017,chrome);
  beam({s*.959,.615,-.99},{s*.968,.61,-3.66},.031,.014,chrome);
  beam({s*.837,1.007,-.508},{s*.674,1.399,-1.4},.041,.044,body);
  for(int j=0;j<14;j++){
   V p(s*.839,.696-j*.026,-.112);
   box(p,{.016,.018,.224},body);
  }
 }
 box({0,1.425,-2.031},{1.38,.065,1.323},body);
 box({0,1.525,-2.09},{.51,.14,.248},M(V(1.13,.52,.101),LIGHT));
 label(36,{0,1.53,-1.96},.293,.09,black);
 box({0,.651,.024},{.431,.114,.02},M(V(1.13,.64,.071),LIGHT));
 label(49,{0,.655,.038},.357,.072,black);
 oval({0,.851,.044},{.069,.038,.014},chrome,16);
 F=old;
}
void rainCity(){
 stepSize=.46;sun=V(-.18,-1,-.31).unit();
 rig[0]={{-1.64,.778,8.63},{.19,.645,-6.17},63,.031,.886};
 rig[1]={{1.05,1.22,6.32},{.14,1.78,-4.61},72,.013,1.02};
 box({0,-.12,-16},{90,.24,91},M(0x46413d,ROAD));
 for(int s:{1,-1}){
  box({s*5.19f,.06,-14},{3,.192,51},M(0x616269,CEMENT));
  for(int j=-7;j<=1;j++)shop(j,s,j*5.33);
  for(int i=0;i<34;i++){
   float z=8-i*1.39;
   box({s*3.728f,.145,z},{.178,.076,1.372},cement);
   if(i%4==1){
    V p(s*3.82,.16,z);
    pipe(p,p+Y*.83,.062,iron);pipe(p+Y*.62,p+Y*.71,.065,ochre);
   }
  }
  for(int i=0;i<6;i++)skyline(s*13,-14*i,13+i%3,5,-s*1.571);
  for(int i=0;i<18;i++)box({s*3.43f,.006,-i*2.61f+6},{.056,.01,2.562},M(0xb37830,PAINT));
 }
 for(int i=0;i<12;i++){
  V a(-5,R(6,12),R(-25,3)),b(5,a.y+.37,a.z-2.49);
  rope(a,b,-Y*R(.61,2.14),.019,coal,24);
 }
 for(int i=0;i<4;i++){
  float x=R(-6,8);
  skyline(x,-45-i*8,21,6,.21);
  for(int j=0;j<11;j++)for(int k=0;k<8;k++)if(R()<.39)
   box({x-7+1.83f*k,2.93f*j+2,-42.4f-i*8},{.83,.44,.04},M(V(.077,.136,.15)*R(.48,.89),LIGHT));
 }
 taxi({.81,0,-.39},-.22);
 truck({-2.51,0,-22},.02);
 // Approaching car shares all sections and running gear with the taxi.
 taxi({-1.66,0,-17.45},PI+.073);
 Frame before=place({-1.66,0,-17.45},disk(PI+.073),Y,disk(PI+.073).cross(Y));
 box({0,.50,-4.59},{1.62,.478,.156},M(0x263135,CHASSIS));
 for(int j=0;j<7;j++)box({0,.389f+j*.042f,-4.69},{.99,.018,.01},iron);
 for(int s:{-1,1}){
  V p(s*.656f,.65,-4.69);
  box(p,{.372,.144,.062},M(0x14171b,METAL));
  for(int i=0;i<2;i++)pipe(p+X*(i*.138-.069),p+X*(i*.138-.069)-Z*.044,.062,M(V(16,14,9),LIGHT),18);
  box(p-Z*.049+Y*.06,{.33,.016,.019},M(V(8,11,13),LIGHT));
  lamp(p-Z*.093,{9,9,7},-Z,.69,.14);
 }
 F=before;
 for(int s:{-1,1}){
  V base(s*3.78,.156,1.04-s*2.5);
  pipe(base,base+Y*8,.087,iron,16);
  V tip=base+Y*6.31-X*(s*1.68);
  beam(base+Y*5.77,tip,.064,.064,iron);
  box(tip,{.894,.14,.434},coal);
  box(tip-Y*.083,{.824,.04,.363},M(V(12,15,16),LIGHT));
  lamp(tip-Y*.18,{14,22,27},-Y,.24,.27);
  for(int i=0;i<4;i++)rope(base+Y*(6.3+i*.14),base+Y*1.2-Z*13,-Y*1.81+X*.64,.018,coal);
 }
 for(int j=0;j<16;j++)box({-1.444,.002,5.73-j*3.61},{.112,.001,1.372},M(0xdbcaaa,PAINT));
 for(int s:{-1,1}){for(int k=0;k<30;k++){float z=R(-12,5);V p(s*3.52,.011,z);box(p,{.132,.011,.281},iron);for(int l=0;l<6;l++)box(p+Y*.008+Z*(l*.041-.116),{.122,.005,.021},coal);}}
 clasts(3.62,-5,8,410,.017);
}
