namespace street {
void stackOfThree(V p) {
 Frame f=place(p);
 parcel({0,.097,0},{.34,.194,.263},wheat,2,true);
 parcel({0,.304,0},{.329,.22,.252},M(0xe2b68a,19),3,true);
 parcel({-.01,.521,0},{.29,.214,.246},M(0xffe6c1,19),1,true);
 // Thin tamper band, continuous across the top and both flanks.
 for(int s:{1,-1}){
  panel({-.01,.588,s*.124},X*.29,Y*.018,red);
  panel({-.01+.1456*s,.588,0},Z*.247,Y*.018,red);
 }
 F=f;
}
void sampleOrange(V p,float turn){
 Frame f=pose(p,turn,0);
 // Wide foot on the rubber mat. Fluted kraft cup with rolled lip.
 M fibre(0xc28752,19);
 pipe({0,.0002,0},{0,.005,0},.037,fibre,46);
 grid([&](float u,float v){
  float t=u*TAU;
  return disk(t)*(.036+v*.0175+v*.0017*sin(t*32))+Y*(.004+.026*v);
 },M(0xe5bc82,19),128,4);
 ring({0,.030,0},X,Z,.0535,.00145,paper,72);
 V c(0,.0499,0);
 fruit(c,0,.048,true);
 V d=V(.85,.32,-.1).unit();
 grid([&](float u,float v){return c+Y*.045+d*(u*.059)+Y*(.015*sin(u*PI))+(Y.cross(d)*.03-Y*.007)*(sin(u*PI)*(v-.5));},M(0x497c26,LEAF),18,8);
 F=f;
}
void readyCart(float h,int load) {
 cart(.347,h);
 Frame f=place({0,.173,.52});
 if(load==1)stackOfThree({});
 if(load==2){
  // The carrier spans both top rails of the shopping cart.
  soft({0,.465,0},{.391,.014,.314},.005,birch);
  for(int s:{-1,1}){
   box({0,.485,.152*s},{.391,.035,.01},oak);
   box({.19*s,.485,0},{.01,.035,.294},oak);
   for(int t:{-1,1})pipe({.181*t,.484,.157*s},{.181*t,.484,.158*s},.002,iron,8);
  }
  for(int k=-1;k<=1;k++)sampleOrange({k*.12,.472,.051+.012*(k==0)},k*1.4+.01);
 }
 F=f;
}
// A parcel depot's low flatbed with an open front and interrupted sides.
void porter(float h,int load){
 Frame save=place({0,0,.347});
 const M panelGreen(0x126e67,PLASTER);
 for(int s:{-1,1}){
  for(float z:{.117f,1.0f}){
   V a(.319*s,.101,z);
   pipe(a-X*.038,a+X*.038,.101,suv::rubber,40);
   for(int j:{-1,1}){
    pipe(a+X*(j*.038),a+X*(j*.041),.071,iron,30);
    ring(a+X*(j*.041),Y,Z,.049,.006,gold,30);
    pipe(a+X*(j*.042),a+X*(j*.049),.021,chrome,22);
   }
   beam(a+X*(s*.045),a+V(s*.045,.134,.044),.056,.009,chrome);
   pipe(a+V(0,.115,.043),a+V(0,.157,.043),.045,iron,16);
  }
  pipe({s*.354,.255,0},{s*.354,h,0},.024,chrome,24);
  oval({s*.354,h,0},.024,chrome,22);
  pipe({s*.354,.26,.888},{s*.354,.483,.888},.014,iron,20);
  pipe({s*.354,.482,0},{s*.354,.482,.888},.015,panelGreen,22);
  pipe({s*.354,.362,0},{s*.354,.362,.888},.011,chrome,18);
  for(int i=1;i<7;i++)pipe({s*.354,.26,i*.126},{s*.354,.48,i*.126},.006,iron,10);
 }
 pipe({-.354,h,0},{.354,h,0},.0156,ink,40);
 for(int i=-23;i<=23;i++)ring({i*.0063,h,0},Y,Z,.01538,.00075,suv::rubber,24);
 for(float y:{.423f,.719f})pipe({-.354,y,0},{.354,y,0},.016,iron,20);
 soft({0,.244,.557},{.847,.068,1.184},.028,panelGreen);
 soft({0,.284,.555},{.808,.012,1.149},.006,M(0x6c8e88,19));
 for(int s:{-1,1})soft({0,.296,.554+s*.57},{.81,.015,.014},.005,panelGreen);
 for(int i=-9;i<=9;i++)panel({i*.041,.2902,.553},X*.002,Z*1.121,M(0x628079));
 for(int s:{-1,1}){
  soft({.35*s,.234,1.15},{.122,.055,.021},.01,gold);
  soft({.35*s,.234,1.162},{.063,.023,.004},.002,paper);
 }
 if(load==1){
  parcel({0,.343,.832},{.152,.106,.122},wheat,2);
  panel({0,.313,.8936},X*.152,Y*.009,red);
 }
 if(load==2){
  sampleOrange({0,.2904,.91},.04);
 }
 F=save;
}
}
