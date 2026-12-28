namespace street {
void stackOfThree(V p) {
 Frame f=place(p);
 parcel({0,.097,0},{.34,.194,.263},wheat,2,true);
 parcel({0,.304,0},{.329,.22,.252},M(0xe2b68a,19),3,true);
 parcel({-.01,.521,0},{.29,.214,.246},M(0xffe6c1,19),1,true);
 for(int s:{1,-1}){
  V q(-.01,.521,s*.125);
  panel(q,X*.291,Y*.053,red);
  pipe(q,q+Z*(.002*s),.022,gold,22);
 }
 F=f;
}
void readyCart(float h,int load) {
 cart(.347,h);
 Frame f=place({0,.173,.52});
 if(load==1)stackOfThree({});
 if(load==2){
  for(int level=0;level<7;level++){
   for(int x=-2;x<=2;x++)for(int z=-1;z<=1;z++){
    float r=.0352;
    fruit({.071*x,.0327+.0698*level,.081*z},0,r,level>=5);
   }
  }
  for(int x=-2;x<=1;x++)for(int z=-1;z<=0;z++)
   fruit({.071*(x+.5),.495,.081*(z+.5)},0,.0352,true);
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
 for(int i=-9;i<=9;i++)panel({i*.041,.2902,.553},X*.002,Z*1.121,M(0x628079));
 for(int s:{-1,1}){
  soft({.35*s,.234,1.15},{.122,.055,.021},.01,gold);
  soft({.35*s,.234,1.162},{.063,.023,.004},.002,paper);
 }
 if(load==1){
  parcel({0,.343,.832},{.152,.106,.122},wheat,2);
  panel({0,.313,.895},X*.154,Y*.02,red);
 }
 if(load==2){
  V p(0,.290+.051,.923);
  fruit(p,0,.054,true);
  for(int j=0;j<2;j++){
   V d=V(j?-.78:.96,.33,j?-.38:.04).unit();
   V q=p+Y*.046;
   grid([&](float u,float v){return q+d*(u*.073)+Y*(.016*sin(u*PI))+(Y.cross(d)*.032-Y*.014)*(sin(u*PI)*(v-.5));},M(0x3d822e,LEAF),11,5);
  }
 }
 F=save;
}
}
