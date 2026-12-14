// Put cable droop between real anchors. A folded hose stays on the road.
void lineOnRoad(V a,V b,float r,M m){
 V prev=a;
 for(int i=1;i<=48;i++){
  float t=i/48.f;
  V p=mix(a,b,t)+X*(sin(8*t)*.22*sin(PI*t));
  p.y=r*.89f+noise(p*3)*r*.29f;
  pipe(prev,p,r,m,7,r,false);prev=p;
 }
}
void generator(V p,float w){
 Frame old=place(p,X*w,Y*w,Z*w);
 box({0,.18,0},{1.05,.134,.62},iron);
 for(int s:{-1,1}){
  pipe({s*.452f,.08,-.275},{s*.452f,.78,-.275},.024,iron);
  pipe({s*.452f,.08,.275},{s*.452f,.78,.275},.024,iron);
  pipe({s*.452f,.78,-.28},{s*.452f,.78,.28},.024,iron);
  box({s*.431f,.094,0},{.183,.153,.46},coal);
  pipe({-.472,.78,s*.275f},{.472,.78,s*.275f},.022,iron);
 }
 box({0,.611,.01},{.827,.219,.557},M(0x9e3722,ASH));
 box({-.17,.354,0},{.47,.29,.535},coal);
 box({.213,.342,0},{.31,.27,.529},metal);
 for(int i=0;i<9;i++)box({.213,.24f+.026f*i,.277},{.293,.011,.033},iron);
 for(int j=0;j<3;j++){
  pipe({-.338f+j*.151f,.38,.26},{-.338f+j*.151f,.38,.312},.043,iron,9);
  box({-.338f+.151f*j,.461,.27},{.026,.016,.011},M(j?V(.059):V(.73,2.62,1.32),LIGHT));
 }
 label(21,{.211,.614,.298},.124,.09);
 for(int i=0;i<8;i++){
  V a(-.3,-.062,.55);
  ring(a+Y*(.079+i*.017)+Z*R(-.017,.02),X,Z,.245+R(0,.028),.012,coal,31);
 }
 rope({-.34,.382,.31},{-.339,.028,.593},V(.061,.016,.121),.014,iron);
 F=old;
}
void facadeDetail(){
 for(int j=0;j<5;j++)for(int i=0;i<6;i++){
  V a((i-2.5f)*3.2f,j*2.98f,0);
  box(a+V(0,1.59,.152),{.055,1.56,.061},bone);
  box(a+V(0,1.947,.152),{2.01,.041,.061},bone);
  box(a+V(0,.811,.165),{2.24,.087,.41},cement);
  box(a+V(1.29,1.5,.14),{.11,3,.126},painted);
  if(i%3!=0){
   if(R()<.72){
    for(int k=0;k<=12;k++){
     V base=a+V(-1.06f+.176f*k,.812,.28);
     pipe(base,base+Y*.91,.012,painted,5);
    }
    pipe(a+V(-1.08,1.72,.28),a+V(1.08,1.72,.28),.025,painted);
   }
   box(a+V(.66,.41,.33),{.867,.566,.498},bone.scale(.72));
   pipe(a+V(.57,.41,.58),a+V(.57,.41,.604),.214,iron,12);
   for(int g=0;g<8;g++)box(a+V(.57,.23+.05*g,.623),{.41,.017,.021},cement);
  }
  if(j==0){
   box(a+V(0,2.76,.16),{3.18,.503,.29},painted);
   if(i==2||i==4)label(26,a+V(.0,2.74,.328),1.22,.293,white);
   box3(a+V(0,2.26,.613),X*3.16,Y*.056+Z*.022,Z*1.21-Y*.39,i%2?M(0x8c3024,ASH):painted);
   for(int k=0;k<=10;k++)box(a+V(-1.48f+.292f*k,1.971,1.187),{.265,.28,.04},i%2?M(0x822d1e,ASH):painted);
  }
 }
}
void hoses(){
 M fabric(0xa46024,ASH);
 lineOnRoad({-5.7,.031,1.98},{-4.77,.029,5.55},.034,fabric);
 lineOnRoad({-4.77,.029,5.55},{.05,.033,8.05},.034,fabric);
 for(int s:{-1,1}){
  V p={-4.69f+s*.62f,.0f,3.71f+s*.59f};
  pipe(p,p+Y*.67,.211,orange,22,.043);
  pipe(p+Y*.31,p+Y*.45,.137,white,22,.106);
  box(p,{.44,.073,.44},coal);
 }
}
