void mill(){
 stepSize=.46;sun=V(-.96,.69,-.51).unit();
 rig[0]={{-1.40,1.58,8.04},{.42,3.46,-5.85},79,.022,1.22};
 rig[1]={{1.43,1.65,7.25},{-.92,3.2,-6.85},74,.022,1.22};
 lamp({-.54,8.94,3.7},{41,47,50},{.84,-1,-.16},.54,.71);
 M wall(0xb7af96,CHALK),roof(0x473d32,CAST),brickwork(0x855b41,CORE);
 box({0,-.105,-7},{22,.21,60},M(0x796f5c,FLOOR));
 box({0,6,-29},{20,12,.34},wall);
 for(int s:{-1,1}){
  float x=s*9;
  box({x,1.5,-9},{.39,3,45},wall);
  box({x,10.36,-9},{.4,1.4,45},wall);
  box({x,2.87,-9},{.7,.22,45},cement);
  for(int i=-7;i<3;i++){
   float z=i*4.6;
   box({x,5.72,z},{.7,11.44,.75},wall);
   box({x,6.24,z+2.3f},{.44,.21,4.6},wall);
   for(int j=0;j<=6;j++)box({x,6.25,z+.4f+j*.63f},{.135,6.69,.052},roof);
   for(float y=3.13;y<9.75;y+=.79){
    box({x,y,z+2.3f},{.14,.06,4.6},roof);
    for(int j=0;j<6;j++){
     if(R()<(s==-1?.37:.79))box({x+s*.08f,y+.39f,z+.715f+j*.63f},{.045,.785,.632},R()<.36?roof:M(0x767f75,PLASTER));
    }
   }
   box({x-s*.34f,5.1,z},{.42,10.22,.398},cement);
   box({x-s*.66f,7.48,z},{1.4,.55,.68},cement);
  }
  box({x-s*.94f,7.97,-9},{.26,.74,44},oxide);
  for(float y:{7.61f,8.33f})box({x-s*.94f,y,-9},{.53,.076,44},roof);
  box3({x*.5f,11.24,-8},X*9-Y*(s*1.72),Y*.13,Z*45,roof);
  for(int j=0;j<10;j++)box({s*(.5f+j*.894f),11.92f-.17f*j,-8},{.12,.18,45},oxide);
 }
 for(float z=-27.6;z<15;z+=4.6){
  beam({-9,10,z},{9,10,z},.14,.22,blue);
  for(int j=0;j<18;j++){
   float x=j-9;
   beam({x,10,z},{x+(j%2?-1.f:1.f),12-.19f*abs(x),z},.12,.09,roof);
   if(j%2==0)beam({x,10,z},{x,12-.19f*abs(x),z},.092,.078,roof);
  }
  if(R()<.66)rope({-8,9.98,z},{7,9.98,z-4.6f},-Y*R(2.4,5.1),.024,coal);
 }
 for(float z:{-17.f,-5.f,4.6f}){
  box({0,8.65,z},{16.9,.65,.51},ochre);
  for(int i=-8;i<=8;i++)box({float(i),8.65,z+.26f},{.05,.66,.07},oxide);
  rails({-8,9,z},{8,9,z},oxide);
 }
 box({-2,8.2,-5},{2.23,.46,.83},roof);
 for(int i=0;i<4;i++)pipe({-2.3f+i*.148f,8,-5},{-2.16f+i*.07f,5.48,-5},.018,coal);
 box({-2.05,5.42,-5},{.56,.32,.27},oxide);
 ring({-2.05,5.12,-5},X,Y,.18,.046,roof);
 for(int i=0;i<6;i++){
  float z=4-i*5.43;
  vessel({5.55,0,z},2.06,6.1,i%2?blue:M(0x9b8669,CAST));
  for(float h:{.52f,1.04f,1.46f}){
   pipe({2.74,h,z+1},{5.25,h,z+1},.17,oxide,20);
   flange({3.42,h,z+1},X,.17,blue);
  }
  for(float x:{2.62f,7.8f})box({x,2.02,z},{.16,4.04,.16},blue);
 }
 box({2.91,4.09,-9},{1.62,.24,34},roof);
 rails({2.12,4.2,-26},{2.12,4.2,8},ochre);
 for(float x:{2.76f,3.18f,-7.9f,-7.3f,-6.75f}){
  float y=x>0?.63:1.46+(x+7.3)*1.24;
  pipe({x,y,-28},{x,y,13},.204,blue,24);
  for(float z=-27;z<13;z+=3.8)flange({x,y,z},Z,.204,oxide);
 }
 for(int j=0;j<9;j++){
  float z=-25+3.88*j; if(j==5||j==3)continue;
  box({-5.35,.29,z},{2.17,.58,2.26},cement);
  pipe({-5.35,1.24,z-.91f},{-5.35,1.24,z+.91f},.735,blue,32);
  for(int k=0;k<13;k++)pipe({-5.35,1.24,z-.87f+.116f*k},{-5.35,1.24,z-.831f+.116f*k},.795,blue,36);
  flange({-5.35,1.24,z+.963f},Z,.49,oxide);
 }
 for(float x:{-2.46f,-1.15f}){
  box({x,.01,-6},{.09,.041,42},oxide);
  box({x,.04,-6},{.047,.024,42},iron);
 }
 box({0,2.3,-28.7},{4.3,4.6,.28},coal);
 label(48,{0,5.48,-28.59},6.5,.98);
 for(int i=0;i<28;i++){
  float x=R(-8,8);
  if(abs(x)<3)continue;
  rope({x,10,-4.6f*(i%6)},{x+R(-.7,.7),R(1.6,7),-4.6f*(i%6)},X*.33,.014,coal);
 }
 for(int i=0;i<15;i++){float x=R(-4.3,-2.73),z=R(-7,7);beam({x,.041,z},{x+R(-.42,.51),.041,z+R(.25,1.51)},.142,.063,oak.scale(.26));}
 for(int j=0;j<4;j++){float x=R(-4,-2),z=R(-5,7);rope({x,.022,z},{x+R(-1.24,1.98),.022,z+R(1.77,3.89)},X*R(-1.2,1.36),.024,coal,32);}
 for(int i=0;i<33;i++){float x=R(-6.3,6.3);if(x>1.5||x< -3.6){V p(x,.03,R(-12,7));for(int j=0;j<74;j++){V a=p+disk(R(0,TAU))*R(.014,.21);V dir=disk(R(0,TAU));tri(a,a+dir*.026,a+Y*R(.08,.53)+dir*R(.01,.21),M(0x627121,LEAF));}}}
 for(int j=0;j<6;j++){float z=3-j*5.43;V p(2.68,1.04,z);pipe(p,p-X*.37,.143,blue,24);flange(p-X*.29,-X,.14,oxide);pipe(p-X*.37,p-X*.61,.031,brass);V centre=p-X*.58;ring(centre,Y,Z,.231,.026,paint.scale(.55),36);for(int k=0;k<6;k++)pipe(centre,centre+(Y*cosf(TAU*k/6)+Z*sinf(TAU*k/6))*.225,.014,oxide);}
 for(int j=0;j<8;j++){V p(-5.35,1.94,-25+j*3.88);if(j==5||j==3)continue;pipe(p,p+Y*.44,.081,oxide,12);box(p+Y*.44,{.51,.25,.4},blue);rope(p-X*.23+Y*.47,p-X*.83-Y*1.46,Z*.3,.023,coal);}
 clasts(7,-13,9,1700,.088);
}
