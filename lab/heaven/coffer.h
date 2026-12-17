// Joinery on the *underside* of the lintel: edge beads, seams and raised floral bosses.
void coffers(){
 M red(0x944127,51),blue(0x265552,51),wood(0x713326,51);
 for(int i=0;i<9;i++){
  float z=(i-4)*.211;
  box({0,10.531,z},{14.96,.158,.207},(i%3?red:wood).scale(.77+.3*hash2(i,36)));
 }
 for(int j:{-1,1}){
  box({0,10.457,j*.923},{14.98,.154,.144},blue);
  for(float t:{.875f,.967f})pipe({-7.48,10.375,j*t},{7.48,10.375,j*t},.017,gold,10);
  for(int i=-7;i<=7;i++)for(float h:{11.17f,11.99f}){
   box({float(i),h,.91*j},{.986,.124,.056},blue);
   oval({float(i),h,.955*j},V(.041),gold,9);
  }
 }
 for(int i=-6;i<=6;i++){
  V center(i*1.19,10.426,0);
  for(float s:{-.058f,.058f})box(center+X*s,{.052,.131,1.85},wood);
  if(i==6)break;
  V a=center+X*.595;
  for(int j:{-1,1}){
   V p=a+X*.574*j;
   box(p,{.111,.158,1.812},blue);
   for(float s:{-.79f,.79f})oval(p+V(0,-.079,s),{.036,.021,.036},gold,8);
   for(float s:{-1.f,1.f})beam(p+Z*.46*s,a+X*.16*j+Z*.85*s,.059,.078,bronze);
  }
  for(float r:{.303f,.352f})ring(a,X,Z,r,.018,bronze,40);
  for(int k=0;k<8;k++){
   V u=disk(k*TAU/8);
   for(int j:{-1,1})curve(a,a+u*.13+u.cross(Y)*.088*j,a+u*.21+u.cross(Y)*.084*j,a+u*.274,.014,gold,7,.65);
  }
  oval(a-Y*.015,{.071,.048,.071},gold,12);
 }
}
// Bronze sun disk in front of both the horizontal beam and the vertical brackets.
void sunDisk(){
 V o(0,11.63,1.54);
 pipe(o-Z*.48,o,1.3,bronze,72);
 pipe(o,o+Z*.05,1.23,M(0x193a38,53),72);
 M amber=glow({1.62,.61,.11});
 for(float r:{.41f,1.11f,1.31f})ring(o+Z*.069,X,Y,r,.039,gold,72);
 ring(o+Z*.084,X,Y,1.024,.015,amber,84);
 for(int i=0;i<12;i++){
  V a=dir(i*TAU/12),b=a.cross(Z),v=o+Z*.107;
  V root=v+a*.29,tip=v+a*.99;
  curve(root,v+a*.61+b*.12,v+a*.88+b*.36,tip,.048,gold,12,.39);
  curve(root,v+a*.52-b*.13,v+a*.82+b*.11,tip,.037,bronze,12,.32);
  for(int j=0;j<3;j++)oval(v+dir(i*TAU/12+j*TAU/36)*1.207,V(.037),gold,8);
 }
 oval(o+Z*.161,{.318,.318,.11},amber,36);
}
