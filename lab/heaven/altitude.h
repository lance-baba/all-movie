// Long ridges descend without seams into the lower cloud layer. The nearby
// shelves provide the footprint for the courtyards above the far mountains.
void ridgeBand(int n,float z,float width,float ceiling,int m){
 vector<V> prev(n+1);
 for(int j=0;j<=m;j++){
  V a,b;
  for(int i=0;i<=n;i++){
   float x=width*(float(i)/n-.5),u=x/width*8.8+ceiling*.25;
   float h=float(j)/m,v=h*2.59;
   float r=fb(u,v,7),fold=1-abs(2*fb(u*2+r,v*1.12,6)-1);
   float w=fb(u*6.7,v*3.83,5);
   float y=ceiling*(.16+.43*r+.092*fold*fold*fold+.055*w+.49*fb(u*.54,v*.5,3)-.18*cos(u*3.79))*sin(PI*h);
   V q(x,y-30,z+h*width*.174);
   if(i&&j){
    V normal=(q-a).cross(q-prev[i]).unit();
    V c=mix(rgb(0x544e4c),rgb(0x233f32),ease(.35,.77,abs(normal.y)+w*.23));
    c=mix(c,rgb(0xb7c8cd),ease(515,695,y+120*(w-.51))*ease(.11,.68,abs(normal.y)));
    quad(b,prev[i],q,a,M(c,ROCK));
   }
   b=prev[i];a=q;prev[i]=q;
  }
 }
}
void highCity(){
 // An asymmetric approach. The stair avenue ends at a single double-eaved hall.
 V court(60,304,-1086);
 for(int j=0;j<8;j++){
  V a=court+V(3*sin(j*.68),-14*j,53*j);
  float w=169-8*j+18*sin(j*.98);
  box(a-Y*102,{w*2,203,55},basalt);
  box(a-Y*1.3,{w*2+2,2.55,55},basalt);
  for(int side:{-1,1}){
   for(int k=0;k<6;k++){
    V b=a+V(side*(40+k*14),-2,23);
    box(b,{1.45,22,4.3},basalt);
    beam(b+Y*4,b+X*side*14+Y*4,.57,.7,stone);
    for(int l=0;l<7;l++)pipe(b+X*side*l*2,b+X*side*l*2+Y*4,.24,stone,6);
   }
  }
  for(int k=0;k<20;k++)box(a+V(0,-.7*k,27+k*1.16),{57,.8,1.4},basalt);
  for(int k:{-1,1})for(int l=0;l<13;l++){
   V b=a+V(k*28,-1.09*l,27+1.8*l);
   box(b,{1.44,5,1.98},stone);
   if(l%6==0)oval(b+Y*2.9,V(1.02),gold,8);
  }
  for(int side:{-1,1}){
   V b=a+V(side*(w-51),0,5);
   if(j==2&&side==1)moonGarden(b,.04,1.4);
   else if(j%4==1&&side==(j==1?-1:1))hamlet(b,0,10,1.14);
   else if(j==0&&side==1)lookout(b,0,.9);
   else {
    V q=b+X*side*12;
    pipe(q-Y,q+Y*3,12,rock,8);
    for(int k=0;k<6;k++)pipe(q+disk(k*TAU/6)*8,q+disk(k*TAU/6)*8+Y*16,.57,old,9);
    if((j+side)%3)roof(q+Y*15,15+j*.6,9+j,side>0?6:4);
    else for(int k=0;k<6;k++)beam(q+disk(k*TAU/6)*8+Y*16,q+disk((k+1)*TAU/6)*8+Y*16,.73,.73,bronze);
   }
   for(int k=0;k<18;k++)mountainPine(a+V(side*R(42,61),0,R(-24,23)),R(7,24));
   for(int k=0;k<5;k++)mountainPine(a+V(side*R(80,145),1,R(19,26)),R(15,34));
  }
  if(j==4||j==7)arch(a-Y*.64,2.4,false);
 }
 for(int k=0;k<9;k++){
  float w=193-5*k;
  box(court+V(0,k*4,-91),{2*w,4,183-6*k},k%2?basalt:stone);
 }
 palace(court+V(0,33,-94),3.75,2,true);
 for(int j:{-1,1}){
  V o=court+V(j*222,0,-128);
  spur(o,118,570,139);
  if(j==-1)hamlet(o,.6,15,1.94);
  else moonGarden(o,-.43,2.16);
  for(int i=0;i<7;i++){
   V p=court+V(j*(337+47*i),R(-123,99),R(-211,248));
   spur(p,91,580,94);
   if(i==0&&j==-1)lookout(p,0,2);
   else for(int k=0;k<34;k++)mountainPine(p+disk(k*2.4)*R(2,35)-Y*4,R(11,33));
  }
 }
 V base(-174,258,-765);
 spur(base,147,580,179);
 pipe(base-Y*11,base+Y*16,77,basalt,24,74);
 for(int i=0;i<8;i++){
  V a=base+disk(i*PI*.25)*55;
  pipe(a,a+Y*38,6,vermilion,16);
  for(int k=0;k<3;k++)pipe(a+Y*(22+4*k),a+Y*(24+4*k),7.41,bronze,16);
 }
 roof(base+Y*34,95,22,8,true);
 observatory(base+Y*146,72);
 pilgrimSteps(base+V(110,-48,83),base+V(36,4,66),12);
 V cliff(283,187,-720);
 spur(cliff,163,520,152);
 lookout(cliff+Z*38,-.18,2);
 temple(cliff+V(55,22,-46),7.7,8,true);
 for(int j:{-1,1})for(int k=0;k<11;k++){
  V p(j*(247+R(12,253)),R(51,207),-490-41*k);
  spur(p,R(53,108),475,91);
  if(k==8&&j==1)hamlet(p,.17*j,10,1.38);
  for(int m=0;m<27;m++)mountainPine(p+disk(2.4*m)*R(4,32)-Y*6,R(14,35));
 }
 // A base for the great stair, part of the mountain on either side.
 for(int j:{-1,1}){
  V p(j*135+42,181,-657);
  spur(p,87,447,128);if(j<0)moonGarden(p,.1,1.77);
  for(int i=0;i<14;i++)mountainPine(p+disk(i*2.4)*R(24,42)-Y*4,R(13,27));
  fall(p+V(0,-12,61),159,11);
 }
 for(int i=0;i<8;i++){
  V p(51+R(-115,112),R(165,197),R(-686,-627));
  spur(p,R(36,69),410,108);
  for(int k=0;k<20;k++)mountainPine(p+disk(k*2.4)*R(2,19),R(12,27));
 }
 for(int i=0;i<15;i++){
  V b(-83+i*21,193+11*sin(i*1.29),-660+R(-12,18));
  spur(b,49,377,108);
  for(int k=0;k<28;k++)mountainPine(b+disk(k*2.4)*R(7,25)-Y*3,R(8,27));
  if(i%4==0)cypress(b-Y,42,0xae3d15);
 }
 pilgrimSteps({53,169,-610},{60,206,-688},22);
 // Cliffs envelop the lower retaining walls and carry the intake channel.
 for(int i=0;i<24;i++){
  V p(-188+i*18,151+19*cos(i*1.32),-615+18*sin(i));
  spur(p,R(32,54),410,154);
  for(int j=0;j<21;j++)mountainPine(p+disk(j*2.41)*R(3,19)-Y*4,R(7,22));
  if(i%4==0)cypress(p-Y*2,R(18,39),i%8?0xd97325:0x96441c);
 }
 for(int j:{-1,1}){
  V b(j*57,126,-554);
  spur(b,43,322,122);
  fall(b+V(0,-8,16),150,17);
  for(int i=0;i<15;i++)mountainPine(b+V(R(-16,13),-3,R(-8,9)),R(6,18));
 }
 // Buttresses tie the temple platforms into the ridge instead of leaving
 // the outermost shelf cantilevered over an empty wall.
 unsigned stash=seed;seed=99871;
 for(int j:{-1,1})for(int i=0;i<13;i++){
  V p=court+V(j*(175-4*i+R(-11,9)),-8*i-R(1,21),-98+37*i);
  spur(p,R(38,67),445,87);
  for(int k=0;k<33;k++)mountainPine(p+disk(k*2.4)*R(3,24)-Y*R(1,6),R(8,28));
  if(i%2==0)cypress(p-Y*5,R(28,56),i%4?0x8b3417:0x43572f);
  if(i==4&&j==-1){
   V b=p+Y*3;
   pipe(b-Y*12,b,23,basalt,10);
   tier(b,18,8,7,false);
  }
 }
 for(int i=0;i<12;i++){
  V p=base+V(-62+i*18,-7-R(4,35),69+R(-12,12));
  spur(p,R(32,53),332,91);
  for(int j=0;j<18;j++)mountainPine(p+disk(j*2.4)*R(2,17)-Y*3,R(11,24));
 }
 for(int i=0;i<16;i++){
  V p=base+disk(i*PI*.125)*60;
  pipe(p-Y*65,p+Y*5,11.6,basalt,12,8.9);
  pipe(p+Y*1,p+Y*6,10,stone,12);
 }
 // The drum supporting the instrument passes through the top of the roof.
 pipe(base+Y*26,base+Y*53,53,vermilion,24,46);
 for(int i=0;i<10;i++)pipe(base+Y*(43+1.24*i),base+Y*(44.4+1.24*i),45+1.93*i,i%3?basalt:bronze,24);
 for(int i=0;i<48;i++){
  V a=base+disk(i*TAU/48)*61+Y*55,b=base+disk((i+1)*TAU/48)*61+Y*55;
  pipe(a,a+Y*5,.79,stone,8);beam(a+Y*4,b+Y*4,.7,.8,stone);
 }
 for(int k=0;k<7;k++){
  V a=court+V(0,-14*k,53*k);
  for(int j:{-1,1}){
   V b=a+V(j*(123-6*k),0,22);
   box(b-X*j*34+Y*2.7,{68,5.5,1.5},plaster);
   for(int m=-1;m<=1;m++)
    beam(b+V(0,6,m*1.2),b+V(-j*68,6,m*1.2),1.42,.58,blacktile);
   if((k+j+2)%3==0){
    V z=b-X*j*23;
    pipe(z-Y*8,z+Y*4,11,basalt,8);
    for(int i=0;i<6;i++){
     V p=z+disk(i*TAU/6)*8;
     pipe(p,p+Y*18,.83,vermilion);
    }
    roof(z+Y*17,15,9,6,true);
   }
  }
 }
 seed=stash;
 ridgeBand(1280,-2680,5480,969,268);
 ridgeBand(1232,-1930,3520,396,245);
}
