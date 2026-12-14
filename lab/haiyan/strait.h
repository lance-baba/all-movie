float surfaceHeight(float x,float z){
 float bend=fb(.251*x,.36*z,3);
 return .46*(fb(x*.31,z*.81,4)-.5)+.115*sinf(1.76*z+.83*x+4.91*bend)+.051*sinf(z*4.731-x*.464+5.238*bend);
}
void sea(float level){
 // A fine mesh near the slipway with coarser offshore intervals.
 skin(533,471,waterMat,[&](float u,float v){
  float a=2*u-1,b=2*v-1;
  float x=a*(33+62*a*a),z=b*(34+31*b*b)-11;
  return V(x,level+surfaceHeight(x,z),z);
 });
 // Interrupted basalt ridgelines on both sides of the strait.
 for(int j=0;j<3;j++){
  float z=j==0?-76.f:j==1?-58.f:-39.f;
  M m=M(0x414851,CLIFF).scale(.92-j*.183);
  for(int i=0;i<2960;i++){
   auto summit=[&](float x){
    float y=fb(x*.0297f+21.46f,5.78+j*9.34,8)*19+fb(x*.292,17+j*1.77,5)*3.1f;
    float fall=remap(.15,.61,fb(x*.035+j*2,2.107,5));
    return V(x,level-3.2f+y*(1.011f-j*.194f)*fall,z+4.2*fb(x*.051f,6.731+j*2.172));
   };
   float x=-163+.11*i;
   V a=summit(x),b=summit(x+.11f);
   quad(a,b,b-Y*42,a-Y*42,m);
  }
 }
}
void waterfront();
void bay(){
 sea(seaY);
 waterfront();
 rig[0]={{25.823,2.039,25.67},{1.061,4.577,-6.233},51,.029,1.071};
 rig[1]={{-17.721,3.216,31.227},{.022,4.524,-6.731},51,.027,1.123};
}
// Beyond the approach, low service wharf and two cargo derricks.
void waterfront(){
 box({-61,-1.374,-18},{36,2.527,5.214},grainy);
 for(int i=0;i<13;i++){
  V p(-44-i*2.48,-.109,-15.578);
  pipe(p-Y*2.62,p+Y*.46,.198,oldSteel);
  if(i%5==0){
   pipe(p,p+Y*5.17,.078,oldSteel,12);
   pipe(p+Y*5.151,p+Y*5.203+Z*.634,.047,ink);
   fixture(p+Y*5.048+Z*.592,V(14,4.39,.89),.184);
  }
 }
 for(int i=0;i<64;i++){
  float x=R(-72,-43);
  oval({x,-1.62,-14.931},{R(.41,1.26),R(.44,1.179),1.232},M(0x393d40,CLIFF),8,.297);
 }
 for(int j=0;j<2;j++){
  V a(-52-j*18,0,-18);
  float h=j?6.1:10.3;
  for(int s:{-1,1})for(int k:{-1,1}){
   V b=a+V(1.682*s,-.216,1.54*k);
   beam(b,a+V(.58*s,h,.41*k),.23,.31,oldSteel);
   beam(b,a+V(-1.167*s,h*.46,1.094*k),.103,.112,navy);
  }
  box(a+Y*h,{4.58,1.35,2.631},oldSteel);
  V b=a+Y*(h+4.256),c=a+Y*(h+.36),e=c+V(j?-5.31:8.068,j?9.4:5.89,-4);
  pipe(c,b,.159,navy);
  beam(c,e,.263,.298,navy);
  beam(c+Y*.777,e,.161,.177,oldSteel);
  for(int k=0;k<9;k++){
   float t=.092*k;
   V top=mix(c+Y*.777,e,t+.046f);
   pipe(mix(c,e,t),top,.038,oldSteel);
   pipe(top,mix(c,e,t+.092f),.038,oldSteel);
  }
  box(c+V(1.574,1.08,.393),{1.148,1.014,1.477},oldSteel);
  box(c+V(1.601,1.226,.406),{1.153,.536,1.493},ink);
  rail(c+V(-2.243,.68,1.24),c+V(2.246,.68,1.24),.851,.881);
  pipe(e,b,.037,ink);pipe(b,c-X*2,.043,ink);
  pipe(e,e-Y*4,.032,ink);pipe(e-Y*4,e-Y*4.49,.13,ink);
  pipe(b,b+Y*.183,.091,alarmRed);
 }
}
