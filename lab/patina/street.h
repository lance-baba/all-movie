void flowers(V p,int hue,int n){
 Frame b=place(p);
 pipe({},Y*.314,.104,M(0x707370,ALLOY),24,.132);
 ring(Y*.31,X,Z,.134,.008,iron);
 for(int i=0;i<n;i++){
  V v=disk(i*2.4f);V t=v*R(.01,.175)+Y*R(.46,.719);
  pipe(Y*.286,t,.0023,0x525f1a,4);
  spray(t-Y*.098,.092,0x658332,7);
  for(int j=0;j<6;j++){
   V q=disk(j*1.047f)*.022;
   oval(t+q+Y*R(-.006,.008),{.019,.017,.018},M(hue).scale(R(.72,1.21)),6,.14);}
  oval(t+Y*.01,.017,0xf5a322,6);}
 F=b;
}
void street(){
 lane();
 for(int j=0;j<3;j++){
  V a(5.84f+.421f*j,.119,.481);
  pot(a,.43+.08*j);
 }
 eye={9.47,1.47,5.57};target={2.42,1.57,2.25};fov=78;shift=.069;
 for(auto &m:sets[1].mat)m.c=m.c*1.58f;
 // Across the road: a raised tram stop, waterfront and business district.
 box({-15.43,.042,3.4},{9.96,.143,16.74},M(0xb3ae9f,CONCRETE));
 for(int i=-6;i<13;i++)box({-10.496,.078,float(i)},{.183,.162,.969},stone);
 for(int j=-1;j<9;j++){
  float z=j*4.6-2.5;
  tree({-18,.09,z},R(4,6),0x84952b,false);
  bush({-15.83,.414,z},1.04,0x8d9e31);
 }
 for(int i=0;i<3;i++){
  V a(-13.96,.114,-2.1+i*1.92);
  pipe(a,a+Y*2.82,.057,iron,12);
  box(a+Y*2.81+X*.9,{2.3,.081,.082},iron);
  if(i!=2){
   panel(a+V(0,1.53,.96),Z*1.91,Y*2.33,M(0x4b7c93,GLASS));
   box(a+V(.9,2.89,.96),{2.32,.083,1.911},M(0xc2deec,GLASS));
   box(a+V(2,2.85,.96),{.109,.218,1.911},iron);
   box(a+V(.39,.51,.96),{.54,.088,1.91},oak);
   box(a+V(.39,.23,.96),{.113,.46,.113},iron);
  }
 }
 for(int i=0;i<2;i++){
  V p(-11,.12,1.5f+i*.23f);
  pipe(p,p+Y*3.14,.042,chrome);
 }
 box({-11,2.6,1.61},{.191,1.09,.74},M(0x037b72));
 Frame stand=place({-10.9,2.57,1.61},-Z,Y,X);
 label(53,{0,.18,.006},.51,.219);label(52,{0,-.138,.006},.56,.149);
 F=stand;
 for(int i=0;i<48;i++){
  float x=-18-i*3;
  box({x,.207,2},{2.999,.37,5.31},tile);
  pipe({x,.38,4.58},{x,1.36,4.58},.036,iron);
  pipe({x,.38,-.58},{x,1.36,-.58},.036,iron);
  for(int j=0;j<4;j++)pipe({x,.64f+j*.24f,4.58},{x-3,.64f+j*.24f,4.58},.019,iron);
 }
 panel({-96,.027,67},X*151,Z*132,M(0x4d8899,WATER));
 for(int j=-3;j<7;j++){
  float z=j*16;
  highrise({R(-76,-63),0,z},14,R(8,21),j%2?1:3);
  highrise({R(-115,-94),0,z+5},15,R(18,45),j%2?2:0);
 }
 for(int i=0;i<25;i++){
  V p(-10.77,.176,6+i*1.48);
  pipe(p,p+Y*.749,.048,iron);
  pipe(p+Y*.625,p+Y*.71,.049,ochre);
 }
 for(int j=0;j<2;j++){
  float x=-3.68-j*4.6;
  for(int k=-1;k<3;k++)
   panel({x,.012,4.55f+k*3},Z*1.54,X*.117,M(0xe9e8d6,PAINT));
 }
 // Soft goods and service on the near table
 for(int t=0;t<3;t++){
  V p(7.3+.185*cosf(t*2.1),.883,1+.185*sinf(t*2.1));
  pipe(p,p+Y*.015,.094,cream,24);
  pipe(p+Y*.015,p+Y*.083,.041,stone,22,.053);
  pipe(p+Y*.083,p+Y*.084,.049,0x48210e,24);
 }
 sun=V(-.618,.877,.626).unit();exposure=.654;
 // Flower seller's stand near the crossing
 Frame f=place({1.67,.123,1.365},disk(-.21),Y,disk(-.21).cross(Y));
 for(int i=-1;i<=1;i++){
  float x=.446*i;
  for(int s:{-1,1}){
   box({x+s*.187,.195,0},{.039,.39,.416},oak);
   for(int j=0;j<4;j++)box({x,.057+j*.091,s*.211},{.403,.078,.021},oak.scale(R(.65,1.25)));
  }
  box({x,.395,0},{.425,.025,.432},oak);
  flowers({x,.41,0},i==0?0xffbc09:i<0?0xffe5be:0xde432d,27);
  flowers({x+.113f,0,.37f},i==0?0xebeabd:i<0?0xb54e8e:0xf14d16,24);
 }
 box({.533,.695,.24},{.028,.905,.035},oak);
 box({.53,1.16,.247},{.446,.24,.031},oak);
 box({.53,1.16,.265},{.416,.21,.012},dark);
 label(49,{.53,1.198,.273},.327,.066);
 label(48,{.53,1.105,.273},.32,.042);
 F=f;
 for(int i=0;i<29;i++){
  V p(R(-.88,.9),R(0,.04)+.15,R(.13,.47));
  if(p.x>.27)spray(p,.13,0x527330,15);
 }
 for(int k=0;k<5;k++){
  float x=4.88+k*.821f;
  cable({x,3.41,.18},{x+.22f,3.28,.37},{x+.51f,3.09,.6},{x+.62f,2.76,1.21},.008,dark);
 }
 for(int j=0;j<70;j++){
  float x=R(.5,8.8),z=R(1.39,2.51);
  V p(x,.122,z);
  panel(p,X*R(.009,.052),Z*R(.01,.062),M(0x756048,CONCRETE));
 }
 // Stepped masonry frontage behind the tram stop, leaving an opening to the pier.
 for(int j=0;j<4;j++){
  float w=5.87f,h=6.8f+(j==1?3.2f:0);
  Frame old=place({-22.3f+.64f*(j%2),0,8.3f+j*5.9f},-Z,Y,X);
  M brick(j==1?0xbb8162:0xe3d5b7,CONCRETE);
  box({0,h/2,-2.7},{w,h,5.4},brick);
  for(int floor=0;floor<h/3.4f;floor++){
   float y=3.24*floor;
   box({0,y+3.1,.14},{5.89,.28,.44},stone);
   for(int k=-1;k<=1;k++){
    V a(k*1.82f,y+1.61,.04);
    box(a,{1.56,2.31,.09},iron);
    panel(a+Z*.051,X*1.43,Y*2.19,M(0x374242,MIRROR).scale(R(.3,.95)));
    for(int l=-1;l<=1;l++)box(a+V(l*.69,0,.099),{.047,2.25,.082},dark);
    box(a+V(0,.51,.099),{1.46,.065,.091},dark);
    box(a+V(0,-1.15,.13),{1.76,.12,.31},cream);
    if(floor>0&&R()<.57){
     box(a+V(0,-.94,.31),{1.39,.32,.41},oak);
     for(int u=-3;u<=3;u++)spray(a+V(.19*u,-.71,.36),.31,0x879a43,30);
    }
   }
  }
  box({0,2.79,.53},{5.69,.13,1.29},j%2?dark:M(0x28524a));
  box({0,2.68,1.14},{5.68,.21,.054},j%2?dark:M(0x28524a));
  F=old;
 }
 // Window counter and stacks of takeaway cups, folded coffee packets.
 box({6.08,.932,-.54},{4.24,.082,.676},oak);
 box({6.08,.461,-.68},{4.17,.92,.361},dark);
 for(int k=0;k<6;k++){
  float x=4.11+k*.146;
  for(int i=0;i<4+(k*7)%13;i++){
   V a(x,.973+.012*i,-.49);
   pipe(a,a+Y*.114,.037,k%3?cream:oak,16,.054);
   ring(a+Y*.114,X,Z,.054,.003,cream,20);
  }
 }
 for(int i=0;i<8;i++){
  V a(5.11f+i*.196f,.973,-.385f+R(-.04,.04));
  M paper(i%3?0xca9052:0x446352,FABRIC);
  box(a+Y*.101,{.164,.202,.112},paper);
  for(int s:{-1,1})
   quad(a+V(-.082,.202,s*.056),a+V(.082,.202,s*.056),a+V(.082,.259,0),a+V(-.082,.259,0),paper);
  box(a+Y*.26,{.169,.017,.022},paper);
  box(a+V(0,.127,.057),{.118,.084,.002},cream);
  label(63,a+V(0,.145,.059),.092,.017,coal);
  label(61,a+V(0,.105,.059),.048,.011,coal);
 }
 // Short slatted blind on just one bay, cord and unequal stacked slats.
 for(int i=0;i<13;i++)
  box3({6.534,2.476-i*.037,.118},X*1.091,V(0,.009,-.006),V(0,.032,.052),oak);
 for(float x:{6.143f,6.927f})pipe({x,2.015,.151},{x,2.51,.151},.006,cream);
 pipe({6.995,1.671,.159},{6.995,2.51,.159},.0029,cream);
 oval({6.995,1.663,.159},{.012,.028,.012},oak,10);
 // Petals collect at the base of the crates, with a few carried to the curb.
 for(int i=0;i<115;i++){
  float x=R(.9,3.1),z=i<80?R(1.87,2.05):R(2.79,2.93);
  V a(x,i<80?.121f:.024f,z);
  oval(a,{.012,.002,.007},i%4?0xd99727:0xbc342d,5);
 }
}
