const M knit(0x264755,WOOL), band(0x162a38,WOOL),mint(0x20a698),dark(0x162131),orange(0xff8626);
const float deck=.964;
const V basePlate(-.15,deck,-.81);
float stepAt(float a,float b){return smooth(sat((frame-a)/(b-a)));}
float workX(int i){return (i-1.5)*.098;}
int job(){return frame<70?0:frame<88?1:frame<103?2:3;}
float drive(int i){
 int start[]={0,74,91,106};
 return i==0?.54*stepAt(0,5)+.46*stepAt(7,12):stepAt(start[i],start[i]+7);
}
void screw(float depth){
 float h=.005+.017*(1-depth);
 auto old=pose(Y*.003,depth*TAU*3,0);
 pipe({},Y*h,.0034,steel,24);
 for(float y=.001;y<h-.001;y+=.0021)ring(Y*y,X,Z,.00355,.00068,iron,20);
 pipe(Y*(h-.003),Y*h,.004,steel,36,.0083);
 pipe(Y*h,Y*(h+.0022),.0083,steel,36);
 for(int i:{-1,1})box(Y*(h+.0022),i==1?V(.012,.0002,.002):V(.002,.0002,.012),dark);
 F=old;
}
void driver(bool power,float angle,float rpm,bool held,bool raised=false){
 auto save=pose({},angle,0);
 auto spin=pose({},rpm,0);
 pipe({},Y*.008,.0016,iron,12,.0033);
 pipe(Y*.008,Y*.049,.0037,steel,6);
 pipe(Y*.036,Y*.055,.008,dark,32);
 for(int k=0;k<8;k++)pipe(Y*.036+turn(k*PI/4)*.0079,Y*.05+turn(k*PI/4)*.0079,.00065,steel);
 F=spin;
 pipe(Y*.052,Y*.065,.01,dark,40,.019);
 pipe(Y*.065,Y*.181,.019,power?mint:orange,48);
 pipe(Y*.06,Y*.067,.0195,power?orange:dark,40);
 pipe(Y*.181,Y*.19,.019,dark,40,.017);
 if(power){
  for(float h:{.074f,.08f,.086f})oval({0,h,.019},.0017,M(0xdbffed,LIGHT),12);
  oval({0,.102,.018},{.007,.012,.003},dark,20);
  for(int k=0;k<5;k++)ring(Y*(.17+.002*k),X,Z,.019,.0005,band,36);
 }else for(int i=0;i<8;i++)pipe(Y*.074+turn(i*PI/4)*.017,Y*.171+turn(i*PI/4)*.017,.0037,dark);
 if(held){
  V wrist(raised?.053:.075,raised?.078:.129,.029);
  form({wrist,{.049,.126,.015},{.03,.129,-.006},{.022,.13,-.019}},{.029,.032,.027,.02},skin,Y,1.28,24,24);
  for(int j=0;j<4;j++){
   float y=.158-.018*j;
   form({{.027,y,-.017},{-.007,y,-.026},{-.023,y,-.015},{-.025,y,.009},{-.013,y,.024},{.004-.003*j,y-.002,.026}},
   {.01,.0096,.0096,.009,.0087,.006},skin,Y,1,18,22);
  }
  form({{.056,.141,.021},{.04,.13,.031},{.025,.116,.034},{.007,.104,.027},{0,.104,.024}},
  {.015,.014,.012,.01,.006},skin,Y,1,20,22);
  if(raised){
   V axis=V(.11,-1,-.21).unit();
   form({wrist,wrist+axis*.038,wrist+V(.018,-.182,-.054),wrist+V(.018,-.34,-.146)},
        {.033,.036,.05,.057},frame>=205?M(0x784233,WOOL):knit,Z,1,28,24);
   pipe(wrist+axis*.008,wrist+axis*.034,.036,frame>=205?ebony:band,32,.039);
  }else{
  form({wrist,wrist+X*.033,wrist+V(.19,-.015,.081),wrist+V(.45,.09,.19)},{.031,.039,.051,.065},knit,Y,1,30,24);
  pipe(wrist-X*.009,wrist+X*.022,.035,band,36,.038);
  }
 }
 F=save;
}
void bench(){
 box(basePlate-Y*.064,{1.35,.068,.704},M(0xa76647,OAK));
 box(basePlate-Y*.015,{.496,.03,.164},M(0xe6ad6c,OAK));
 for(int k=0;k<4;k++){
  auto back=place(basePlate+X*workX(k));
  box({0,.002,-.016},{.044,.004,.085},ironK);
  pipe({0,.004,-.041},{0,.041,-.041},.007,gilt,28);
  pipe({0,.041,-.041},{0,.047,-.066},.007,gilt,28);
  oval({0,.047,-.066},.009,gilt,24);
  screw(drive(k));
  F=back;
 }
}
