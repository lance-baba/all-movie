void stairs(V a,float length,float rise,int s){
 Frame old=place(a,-X*s,Y,-Z);
 int n=ceil(rise/.217);
 for(int i=0;i<n;i++){
  float t=(i+.5f)/n;
  box({0,t*rise,t*length},{.853,.072,length/n},oldSteel);
  box({0,t*rise+.021,t*length-length/n*.5},{.854,.039,.028},golden);
 }
 for(int j:{-1,1}){
  V p(j*.434,0,0),q=p+V(0,rise,length);
  beam(p,q,.092,.197,whitewash);
  for(int i=0;i<=5;i++){V u=mix(p,q,i/5.f);pipe(u,u+Y*.981,.024,jadeSteel);}
  for(float h:{.52f,.985f})pipe(p+Y*h,q+Y*h,.027,jadeSteel);
 }
 F=old;
}
void gantries(){
 for(int s:{-1,1}){
  for(float z:{-.84f,-5.9f,-12.54f,-19.41f,-25.71f}){
   float x=s*4.948;
   box({x,2.782,z},{.364,5.564,.466},whitewash);
   for(int j:{-1,1})box({x+.198*j,2.782,z},{.062,5.564,.717},jadeSteel);
   box({x,.793,z},{.482,1.583,.763},navy);
   beam({x,4.09,z},{x-1.57*s,5.621,z},.208,.276,whitewash);
   pipe({x+.267*s,.16,z+.259},{x+.267*s,5.342,z+.259},.053,oldSteel,14);
   if(z> -1){
    box({4.219*s,2.749,-.853},{1.319,5.496,.519},whitewash);
    box({4.219*s,1.282,-.56},{1.35,2.567,.159},jadeSteel);
    box({3.604*s,2.43,-.533},{.261,4.862,.239},golden);
    for(int i=0;i<9;i++)box3({3.603*s,.316+.491*i,-.407},X*.259,Y*.198,Z*.018,navy);
    for(int j=0;j<12;j++)for(int k=0;k<7;k++)fasten({s*(3.851+j*.075),.23+k*.337,-.4805});
    life({4.301*s,3.344,-.466});
    V p(3.728*s,3.744,-.418);
    box(p,{.262,.517,.326},ink);
    pipe(p-X*.186,p+X*.186,.138,oldSteel,18);
    for(int j=0;j<2;j++){
     V h(4.824*s,4.351+j*.346,-.458);
     box(h,{.329,.335,.319},ink);
     pipe(h,h+Z*.191,.117,j?alarmRed:seal,18);
    }
   }
  }
  for(int i=0;i<3;i++)ribs({5.242f*s,.291f+i*.217f,-1.477},{5.242f*s,.291f+i*.217f,-24.89},.056,i==1?red:oldSteel);
  rail({5.829f*s,1.128,-1.261},{5.829f*s,1.128,-23.661},.958,1.278);
  box({5.091*s,5.492,-14.216},{1.64,.357,27.361},jadeSteel);
  box({5.875*s,5.621,-14.22},{.156,.282,27.434},whitewash);
  rail({5.86*s,5.786,-.615},{5.86*s,5.786,-27.81},1.049,1.342);
  // Short enclosed crew compartment and an open stairwell.
  box({4.948*s,2.695,-15.78},{1.598,5.391,6.521},whitewash);
  box({4.936*s,1.036,-15.81},{1.651,2.071,6.57},green);
  for(int k=0;k<3;k++){
   V a(5.737*s,3.439,-13.824-k*1.797);
   pipe(a,a+X*(.121*s),.337,navy,42);
   pipe(a+X*(.121*s),a+X*(.152*s),.267,k==1?warm:seal,42);
   ring(a+X*.152*s,Y,Z,.282,.024,alu,40);
   for(int j=-1;j<2;j++)pipe(a+V(.175*s,.123*j,-.26),a+V(.175*s,.123*j,.26),.011,oldSteel,8);
  }
  stairs({4.255*s,0,-6.62},5.54,5.783,s);
  life({5.451*s,2.606,-12.404});
  // Deck lockers, stowed hoses and fire mains.
  for(int k=0;k<5;k++){
   V p(5.199*s,1.971,-2.27-1.86*k);
   if(k%2==0){
    box(p,{.714,1.655,1.528},k?oldSteel:jadeSteel);
    for(int j=0;j<13;j++)box3(p+V(.372*s,.52-.052*j,0),X*.091+Y*.04,Y*.027,Z*1.33,ink);
    for(int j=0;j<4;j++)pipe(p+V(.386*s,-.239,-.56+.35*j),p+V(.395*s,-.497,-.56+.35*j),.026,alu);
   }
  }
  for(int k=0;k<3;k++)ribs({5.456*s,5.261-k*.173,-1.006},{5.456*s,5.261-k*.173,-16.332},.048,k==1?red:ink);
  for(float z:{-2.2f,-11.78f,-19.94f}){
   V p(5.881*s,5.281,z);
   pipe(p-Y*.011+X*.331*s,p+Y*.204-X*.216*s,.031,ink);
   fixture(p-Y*.115+X*.321*s,z==-11.78f?V(7.42,11.52,15.88):V(22.56,9.76,1.683),.184);
  }
  V landing(4.594*s,2.71,.246);
  pipe(landing-Z*.832,landing,.046,jadeSteel);
  fixture(landing-Y*.092,V(4.437,2.124,.711),.142);
  for(float z:{-3.02f,-14.486f,-23.78f}){
   V p(6.673*s,1.449,z);
   pipe(p-X*.776*s-Y*.362,p,.033,oldSteel);
   fixture(p-Y*.083,z==-3.02f?V(6.87,3.916,1.48):V(2.05,3.41,4.12),.103);
  }
  // Outboard winches and working tackle.
  for(float z:{-1.83f,-22.78f}){
   V p(4.884*s,5.776,z);
   for(int j:{-1,1}){
    box(p+Z*(.39*j)+Y*.396,{.766,.786,.072},oldSteel);
    pipe(p+Y*.546+Z*(.39*j),p+Y*.546+Z*(.53*j),.48,jadeSteel,28);
   }
   for(int j=-8;j<=8;j++)ring(p+V(0,.521,j*.039),X,Y,.346,.021,walnut,28);
  }
  // Wheelhouse service side, asymmetric equipment.
  if(s>0){
   for(int j=0;j<3;j++){
    V p(5.044,6.375,-8.163-j*1.218);
    box(p-Y*.49,{1.292,.249,.953},oldSteel);
    pipe(p-X*.601,p+X*.601,.46,creamcoat,38);
    for(int sign:{-1,1}){
     polish(p+X*.602*sign,{.144,.453,.453},whitewash);
     ring(p+X*.43*sign,Y,Z,.469,.036,red,32);
    }
   }
  }
  for(int j=0;j<2;j++){
   V a(s*(4.17+j*.76),5.771,-16.135);
   pipe(a,a+V(0,3.95-j*.697,-.766),.367,jadeSteel,36,.287);
   pipe(a+V(0,3.91-j*.697,-.759),a+V(0,4.664-j*.697,-.931),.341,ink,36,.307);
  }
  box({s*4.58,6.86,-16.039},{1.974,2.342,3.844},red);
  box({s*4.58,7.681,-16.039},{2.012,.179,3.87},whitewash);
  for(int j=0;j<8;j++)box({5.581*s,6.712+j*.09,-15.971},{.089,.056,2.566},ink);
 }
 // Open lower deck except for the bridge and the aft crossway.
 for(int j=0;j<7;j++){
  float z=-1.001-j*1.126;
  box({0,5.398,z},{11.27,.412,.186},oldSteel);
  box({0,5.195,z},{11.08,.077,.326},whitewash);
  if(j%2==1){
   box({.347,5.079,z},{1.517,.137,.181},coolWhite);
   lamp({.347,4.924,z},{1.18,2.94,4.732},-Y,-.2,.196);
  }
 }
 box({0,5.683,-4.63},{11.743,.212,8.81},green);
 box({0,5.798,-24.847},{11.728,.434,4.949},green);
 for(int s:{1,-1})rail({-5.842,6.012,-24.847+2.466*s},{5.842,6.012,-24.847+2.466*s});
 // Facia and sign formed by the structural girder.
 box({0,5.918,-.426},{11.702,1.261,.438},whitewash);
 for(int s:{-1,1})box({0,5.918+.618*s,-.178},{11.819,.098,.196},green);
 label(19,{0,5.929,-.201},4.721,.814,M(0x182b2d,BOARD));
 for(int i:{-1,1}){
  V p(i*1.497,6.527,.382);
  pipe(p-Z*.72,p,.031,ink);
  fixture(p-Y*.081,V(1.78,1.01,.45),.128);
 }
 rail({-5.824,6.553,-.312},{5.824,6.553,-.312},.84);
}
void house(){
 // Set-back wheelhouse with real windows, frames, consoles and ceiling strips.
 box({-.632,6.28,-5.447},{7.913,1.017,5.267},whitewash);
 box({-.63,6.805,-5.447},{8.176,.162,5.642},jadeSteel);
 box({-.632,8.554,-5.447},{8.352,.202,5.979},jadeSteel);
 box({-.632,8.447,-5.447},{8.53,.109,6.178},whitewash);
 box({-.632,7.568,-7.942},{7.886,1.926,.105},oldSteel);
 for(int i=-4;i<=4;i++){
  V p(-.632+.848*i,7.634,-2.897);
  box3(p,X*.848,Y*1.554+Z*.263,Z*.047,smoke);
  box3(p-X*.41,X*.082,Y*1.654+Z*.279,Z*.149,whitewash);
  box3(p-X*.379+Z*.061,X*.025,Y*1.654+Z*.279,Z*.05,seal);
  if(i%2==0){
   pipe(p+V(.31,-.721,-.014),p+V(-.111,.169,.127),.018,ink);
   pipe(p+V(-.111,-.47,.021),p+V(-.111,.44,.169),.015,seal);
  }
  box(p+V(0,-.698,-.617),{.834,.917,.714},navy);
  if(i<1&&i>-3){
   box3(p+V(.134,-.133,-.599),X*.503,Y*.32+Z*.068,Z*.087,ink);
   pipe(p+V(.134,-.133,-.599),p+V(.134,-.468,-.599),.048,ink);
  }
 }
 for(int s:{1,-1}){
  V p(-.632+s*3.843,7.63,-5.426);
  box(p,{.064,1.543,5.19},smoke);
  for(int j=0;j<6;j++)box(p+Z*(2.52-j*.995),{.174,1.638,.077},whitewash);
  box(p-Z*1.7,{.16,1.74,1.67},jadeSteel);
  box({s*2.254,8.32,-5.831},{2.58,.052,.099},warm);
 }
 for(float x:{-3.77f,-.854f,1.55f}){
  lamp({x,8.14,-5.671},V(8.9,3.456,.922),-Y,-.29,.246);
  box({x,7.553,-7.872},{1.198,.714,.113},M(V(.57,.232,.077),LIGHT));
 }
 for(int s:{-1,1}){
  V p(s*5.596,6.528,-.66);
  pipe(p-Y*.835,p+Y*1.81,.062,navy,18);
  pipe(p+Y*1.62,p+Y*1.79,.171,ink,16);
  pipe(p+Y*1.79,p+Y*2.02,.119,s<0?alarmRed:M(V(.063,9,5.738),LIGHT),16);
  pipe(p+Y*2.02,p+Y*2.059,.145,ink,18);
  rope(p+Y*1.58,V(-.686,10.437,-5.495),-Y*.53,.012,seal);
 }
 // Twin mast feet, radio whips, radar platform, conduits and stays.
 for(int s:{-1,1}){
  pipe({-.69+.839*s,8.65,-5.578},{-.69+.067*s,12.48,-5.578},.095,whitewash,14,.059);
  rope({-.69,12.168,-5.578},{s*3.211,8.659,-7.86},-Y*.19,.011,ink);
  V a(3.743*s,5.883,-20.832);
  box(a+V(.719*s,-.144,0),{1.943,.292,.673},jadeSteel);
  pipe(a,a+V(.513*s,4.33,0),.152,creamcoat,16,.072);
  pipe(a+V(.513*s,4.33,0),a+V(2.631*s,4.104,0),.069,creamcoat,16);
  rope(a+V(.313*s,2.648,0),a+V(2.631*s,4.104,0),-Y*.133,.027,navy);
  rope(a+V(2.631*s,4.104,0),a+V(2.631*s,1.621,0),-X*.043,.016,ink);
 }
 for(int j=0;j<4;j++){
  V a(-.69,9.327+j*.907,-5.578);
  float span=1.912-.196*j;
  pipe(a-X*span,a+X*span,.051,jadeSteel,12);
  for(int s:{-1,1}){
   pipe(a+X*span*s,a+X*span*s+Y*(.44+.161*j),.013,ink);
   pipe(a-Y*.496,a+X*(s*.757),.031,green);
  }
 }
 box({-.68,9.62,-5.354},{1.919,.279,.804},whitewash);
 pipe({-.69,11.614,-5.578},{-.69,13.213,-5.578},.056,ink,14);
 pipe({-.69,13.21,-5.578},{-.69,13.441,-5.578},.094,warm,16);
 for(int i=0;i<4;i++){
  V p(R(-4.338,2.912),8.618,R(-7.786,-6.611));
  pipe(p,p+Y*.756,.041,oldSteel);pipe(p,p+Y*R(1.23,3.843),.012,ink);
 }
}
