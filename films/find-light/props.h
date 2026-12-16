// Radius in the XY plane. Form a continuous rounded lip between both faces.
void slab(V p,float w,float h,float depth,float r,M m){
 auto edge=[&](int i){
  i%=64;int s=i/16;float a=(s+(i%16)/15.f)*PI*.5;
  return V((s==0||s==3?1:-1)*(w*.5-r)+r*cos(a),(s<2?1:-1)*(h*.5-r)+r*sin(a),0);};
 V v=Z*(depth*.5);
 for(int i=0;i<64;i++){
  V a=p+edge(i),b=p+edge(i+1);
  quad(a-v,b-v,b+v,a+v,m);tri(p+v,a+v,b+v,m);tri(p-v,b-v,a-v,m);
 }
}
void devices(){
 auto parent=pose({-.079,.018,.018},.19,0);
 auto f=place({.444,.407,-.107});
 speaker=F.pt(Y*.049);
 home::lathe({{0,0},{.045,0},{.053,.006},{.059,.028},{.061,.051},{.057,.071},{.049,.078},{0,.078}},M(0x343b43,FIBRE));
 for(int i=0;i<44;i++){
  float h=.008+.00139*i;
  float r=h<.028?.053+(h-.006)*.273:h<.051?.059+(h-.028)*.087:.061-(h-.051)*.2;
  ring(Y*h,X,Z,r,.00059,M(i%2?0x6c737b:0x515a63,FIBRE),84);
 }
 float response=phase(3.82,4.17)-phase(7.38,7.68);
 for(int j=0;j<112;j++){
  float a=TAU*j/112;
  float k=.5+.5*sin(2*a-7*t);
  pipe(Y*.077+turn(a)*.051,Y*.077+turn(a+TAU/112)*.051,.0024,
   response>.01?M(V(.026,.34+1.7*k,3)*response,LIGHT):M(0x78808b),9);
 }
 pipe(Y*.078,Y*.079,.046,0x161e29,80);
 for(int j:{-1,1}){
  box({.027*j,.0793,0},{.009,.0005,.001},0xf8efe5);
  if(j==1)box({.027,.0793,0},{.001,.0005,.009},0xf8efe5);
 }
 for(int j=-2;j<=2;j++)oval({j*.0045,.0795,0},{.0013,.0007,.0013},M(V(.3,1,2)*(.06+response),LIGHT));
 F=f;F=parent;
 float lift=phase(7.5,9.25),ringing=phase(7.26,7.4)-phase(11.16,11.29);
 float shake=sin(83*t)*ringing*(.003+.001*sin(t*10));
 float sweep=sin(t*3.18)*.34*(1-phase(6.8,7.26));
 cell={-.68+.08*sweep+.18*lift+shake,.105+.55*lift+.008*sin(t*4),-.57+.041*cos(t*3)};
 auto old=pose(cell,sweep+.12*lift,-.166+.12*lift,-.22+.15*lift+shake*6);
 lamp=F.pt({.006,.056,-.01});axis=F.vec(-Z);flash=1-phase(11.36,11.44);
 slab({},.076,.154,.011,.011,M(0xe2ad65,METAL));
 slab(-Z*.0056,.075,.153,.001,.01,0x35666a);
 slab({-.015,.055,-.007},.039,.04,.003,.009,0x203136);
 for(int i=0;i<3;i++){
  V p(-.025+(i==2?.018:0),.055+(i==2?0:i?.009:-.009),-.009);
  pipe(p,p-Z*.002,.008,iron,44);pipe(p-Z*.002,p-Z*.0025,.0067,0x091723,44);
  ring(p-Z*.0026,X,Y,.0041,.00046,0x4f7993);
  oval(p-Z*.0028+V(.002,.002,0),.001,0x9badb1);
 }
 pipe({.006,.056,-.006},{.006,.056,-.009},.004,M(V(6,6,5)*flash,LIGHT),40);
 slab(Z*.006,.073,.151,.001,.01,0x060814);
 slab(Z*.0067,.069,.146,.0005,.008,M(V(.012,.115,.173)*(.12+ringing),LIGHT));
 slab({0,.067,.007},.019,.004,.0005,.0019,0x040506);
 if(ringing>.01){
  M lit(V(.67,2.1,2.3),LIGHT);
  for(int j=0;j<3;j++)ring({0,.014,.0072},X,Y,.014+fmod(t*.026+.005*j,.015),.00068,lit);
  slab({0,.014,.0074},.012,.022,.0006,.002,lit);
  slab({0,.014,.0079},.009,.017,.0006,.001,0x063641);
  pipe({0,-.044,.007},{0,-.044,.0076},.011,M(V(3,.08,.04),LIGHT),40);
  for(float a:{-.785f,.785f}){V d=V(cos(a),sin(a),0)*.005;V p(0,-.044,.008);pipe(p-d,p+d,.001,lit);}
 }
 // Right hand grips the lower third, fingers wrap behind the handset.
 form({{.18,-.285,.13},{.097,-.147,.084},{.058,-.089,.05},{.052,-.071,.044}}, {.057,.046,.04,.039},suit,X,.93,26,28);
 form({{.06,-.084,.044},{.05,-.064,.032},{.046,-.033,.021},{.045,-.01,.013}}, {.026,.028,.023,.011},skin,X,.85,28,22);
 for(int i=0;i<4;i++){
  float y=-.061+i*.018;
  form({{.051,y,.015},{.051,y,-.006},{.032,y,-.016},{.006,y,-.016},{-.016-i*.005,y,-.014},{-.021-i*.005,y,-.012}},
  {.011,.010,.0086,.0083,.0076,.001},skin,Y,1,20,26);
  oval({-.013-i*.005,y,-.021},{.006,.005,.0018},0xe3ab8c,20);
 }
 float press=phase(10.48,11.17)-phase(11.31,11.73);
 V tip=mix(V(.035,-.014,.021),V(0,-.044,.015),press);
 form({{.054,-.056,.03},{.048,-.036,.037},mix(tip,V(.043,-.02,.034),.48),tip,tip-X*.006},{.017,.014,.011,.009,.002},skin,Z,.87,20,24);
 oval(tip+Z*.008,{.006,.005,.0017},0xe9b595,18);
 F=old;
}
