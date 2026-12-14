void crag(V p,V radii,int n=18){
 float phase=R(0,10);
 M m=M(0x373532,CLIFF).scale(R(.39,1.47));
 V rows[2][128];
 for(int j=0;j<=n/2;j++){
  float h=PI*j/n*2-PI*.5;
  for(int i=0;i<n;i++){
   float u=TAU*i/n;
   V q=disk(u)*powf(abs(cosf(h)),.66)+Y*copysignf(powf(abs(sinf(h)),.84),h);
   float v=.82f+.53f*fbm(q*V(1.9,2.7,1.8)+V(phase),4);
   q.x+=q.y*.26;
   rows[j%2][i]=p+q*radii*v;
  }
  if(j)for(int i=0;i<n;i++){int k=(i+1)%n;
   quad(rows[j%2][i],rows[(j+1)%2][i],rows[(j+1)%2][k],rows[j%2][k],m);
  }
 }
}
void beacon(V p,float r){
 Frame f=place(p,X*r,Y*r,Z*r);
 pipe({0,-2,0},{0,6.7,0},1.377,creamcoat,40,.844);
 pipe({0,2.7,0},{0,4.4,0},1.084,red,40,.989);
 pipe({0,6.4,0},{0,6.78,0},.96,ink,40,1.269);
 pipe({0,6.78,0},{0,7.33,0},.751,red,40);
 pipe({0,7.33,0},{0,8.69,0},.628,warm,24);
 pipe({0,8.69,0},{0,9.551,0},.921,ink,28,.087);
 pipe({0,9.1,0},{0,10.21,0},.022,ink);
 for(int i=0;i<12;i++){
  V a=disk(i*TAU/12);
  pipe(a*1.214+Y*6.741,a*1.214+Y*7.62,.031,metal);
  pipe(a*.644+Y*7.21,a*.644+Y*8.79,.036,ink);
 }
 for(float y:{7.f,7.325f,7.63f})ring(Y*y,X,Z,1.206,.024,metal);
 lamp({0,8,0},V(18,8,1.9),Z,-1,.2);
 F=f;
}
void sea(float level){
 skin(337,273,waterMat,[&](float u,float v){
  float x=(u-.5)*201,z=v*132-89;
  float h=.48*(fb(x*.241,z*.5,5)-.5)+.077*sinf(z*2.44+.79*x+fb(x,z,3)*2.1);
  return V(x,level+h,z);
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
void marker(V p,bool light){
 pipe(p,p+Y*4.26,.068,ink,12,.044);pipe(p,p+Y*1.12,.103,metal,15);
 for(int i=0;i<4;i++)pipe(p+Y*(i*.22),p+Y*(.11+i*.22),.106,golden,16);
 pipe(p+Y*4.25,p+Y*4.41-X*.77,.05,ink);
 if(light)fixture(p+Y*4.27-X*.77,V(26,11,3));
}
void beach(){
 sea(-3.9);
 // Eroded prominence, with stacks along the water and a cut shelf for the light.
 for(int k=0;k<255;k++){
  float x=R(-12.2,12.2),z=R(-5.27,5.27);
  float ext=sqrtf(sq(x/12)+sq(z/6));
  if(ext>1)continue;
  float ground=2.19f-5.8f*powf(ext,1.4f)+1.677*(fb(x*.46,z*.55,5)-.5);
  float size=R(.24,1.617);
  crag({x-20,ground-size*1.72,z-27},{size*.746,size*1.77,size*.94},24);
 }
 for(int k=0;k<104;k++){
  float x=R(-29,-11),z=R(-23,-21.1),r=R(.24,1.15);
  crag({x,-3.92,z},{r,r*R(.36,2.16),r*1.42},18);
 }
 crag({-20,-2.3,-27},{5.331,3.831,3.787},88);
 beacon({-20,2.1,-27},.674);
 box({-21.33,2.139,-26.932},{2.424,1.216,1.722},creamcoat);
 box({-21.33,2.763,-26.932},{2.576,.17,1.876},red);
 for(int k=0;k<3;k++)box({-22.143+k*.533,2.297,-26.039},{.269,.416,.059},k==1?ink:warm);
 for(int k=0;k<22;k++){
  float a=k*.285f;
  V u=V(-20,2.11,-27)+disk(a)*1.811;
  pipe(u-Y*1.431,u+Y*.418,.021,metal);
  pipe(u+Y*.415,V(-20,2.525,-27)+disk(a+.286)*1.811,.021,metal);
 }

}
void road(){
 bool wide=setID==2;
 box({-1.51,-.31,-19},{8.94,.62,78},tar);
 truck();
 for(int i=-10;i<=3;i++){
  float z=i*5.5;
  box({-1.49,.001,z},{.098,.0014,2.8},M(0xb8a26b,TAR));
  for(int s:{1,-1})box({-1.51+s*3.63,.001,z},{.11,.0013,5.496},M(0xdbdbca,TAR));
 }
 for(int i=0;i<65;i++){
  float z=R(-51,11);
  crag({R(5.56,9.9),R(-.41,5.2),z},{R(.76,2.89),R(2.8,9),R(1.23,5.98)},32);
 }
 for(int i=0;i<633;i++){
  float z=R(-44,11),x=R(2.34,4.2),r=R(.012,.142)*(.23+x-2.34);
  crag({x,0,z},{r,r*R(.23,1.54),r*R(.45,1.8)},8);
 }
 for(int i=-21;i<=6;i++){
  float z=i*2.53,x=-5.55;
  box({x,.372,z},{.153,.771,.175},metal);
  for(int k=0;k<2;k++){
   box({x+.106,.457+k*.188,z},{.082,.178,2.526},ink);
   box({x+.164,.487+k*.185,z},{.077,.055,2.529},alu);
  }
  box({x,.781,z},{.122,.163,.062},seal);box({x,.811,z+.033},{.093,.059,.012},M(V(1,.247,.039),LIGHT));
 }
 for(int i=0;i<6;i++){
  float z=5.8-12*i;
  V p(2.61,0,z);
  marker(p,true);
  if(i>0)for(int s:{1,-1})rope(p+Y*4+X*(s*.06),p+Y*4+X*(s*.06)+Z*12,-Y*.535,.013,seal);
 }
 if(wide){
  rig[0]={{1.401,1.692,10.135},{-3.823,1.919,-3.048},48,.016,1.055};
  rig[1]={{1.02,2.9,6.36},{-1.084,1.14,-2.413},44,.015,1.0};
  beach();
 }else{
  rig[0]={{2.461,.934,2.791},{.243,.882,-.241},40,.027,.98};
  rig[1]={{-3.82,1.28,5.6},{0,1.234,-1.74},42,.021,.93};
  Frame f=place({-4.87,0,-3.3},-Z,Y,X);
  box({0,2.68,-1.18},{18,5.36,2.36},lime);
  for(int j=-2;j<=2;j++){
   V q(j*3.251,1.923,.083);
   opening(q,2.581,1.756,5,ink,j!=0,0);downpipe(q.x-1.562,4.7,.15,.061,ink);
   box(q+Y*1.081+Z*.272,{3.15,.139,.753},jade);
   if(j%2==0)fixture(q+Y*.984+Z*.489,V(9,4.1,1.12));
  }
  F=f;
  lamp({-1.4,4.7,-1.8},{9,15,21},-Y,-.32,.49);
  marker({2.446,0,-3.14},true);
 }
}
