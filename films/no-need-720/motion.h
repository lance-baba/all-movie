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
// Positive Y faces the viewer from above. Tightening is clockwise.
float turnAngle(int i,float depth){
 return i==0?-1.64f*depth:-TAU*3*depth;
}
void screw(int i,float depth){
 float h=.005+(i?.017:.001)*(1-depth);
 auto old=pose(Y*.003,turnAngle(i,depth),0);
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
  // Release the grip between two short turns. The screw and bit stay seated.
  float reset=power||raised?0:stepAt(4.75,7);
  float relax=power||raised?0:sin(PI*reset);
  auto grip=pose({},power||raised?0:.33+.86*reset,0);
  V wrist=raised?V(.047,.079,.022):V(.076,.127,.015);
  // Palm heel, thenar pad and the knuckles on the far side of the cylinder.
  oval({.039,.128,-.002},{.019,.036,.029},skin,44);
  oval({.044,.128,.014},{.023,.032,.021},skin,44);
  V heel(.043,.123,.005);
  form({wrist+X*.007,wrist,heel,{.031,.128,-.007}},{.026,.027,.030,.013},skin,Y,1,36,24);
  float heights[]={.159,.141,.122,.103};
  float radii[]={.0085,.0096,.0099,.0092};
  float arcs[]={1.16,1.45,1.46,1.08};
  for(int j=0;j<4;j++){
   float r=radii[j],y=heights[j],end=arcs[j]-.21*relax;
   vector<V> points={{.036,y-.004,-.012},{.022,y,-.024}};
   vector<float> sizes={r*1.24f,r*1.12f};
   for(int n=0;n<=10;n++){
    float f=n*.1f,a=-1.585+(end+1.585)*f;
    float radius=(power?.019:.0205)+r+.004*relax*f;
    points.push_back({-radius*cosf(a),y+.003*sinf(PI*f)-.003*j*f/3,radius*sinf(a)});
    sizes.push_back(r*(1-.14*f+.064*cos(4*PI*f)));
   }
   form(points,sizes,skin,Y,1,36,44);
   oval(points.back(),sizes.back(),skin,34);
   V nailCenter=points[points.size()-2];
   V normal(-cosf(end-.23),0,sinf(end-.23));
   auto nail=place(nailCenter+normal*(sizes.back()*.99),Y.cross(normal),Y,normal);
   oval({},{.0055,.0047,.0009},0xd99d83,22);
   F=nail;
  }
  // The thumb reaches the rocker from the other side. Its pad depresses
  // only during a powered stroke, then rolls back before moving on.
  float press=0;
  if(power&&!raised)for(float start:{74.f,91.f,106.f})
    press+=stepAt(start-1,start)*(1-stepAt(start+7,start+8));
  float y=power?.115-.013*press:.126;
  V pad(.004+.008*(1-press),y,.032+.003*relax-.0015*press);
  form({{.048,.132,.013},{.044,.136,.026},{.030,.131,.037},pad+V(.007,.006,.004),pad},
       {.018,.015,.013,.011,.010},skin,Y,.93,40,40);
  oval(pad,{.010,.010,.0097},skin,28);
  oval(pad+V(.003,.003,.0105),{.006,.0068,.002},0xe8af92,22);
  if(raised){
   V axis=V(.14,-1,-.23).unit();
   form({wrist+Y*.015,wrist,wrist+axis*.027},{.023,.026,.029},skin,Z,1.04,24,20);
   form({wrist+axis*.015,wrist+axis*.054,wrist+V(.022,-.182,-.054),wrist+V(.018,-.34,-.146)},
        {.03,.035,.05,.057},frame>=205?M(0x784233,WOOL):knit,Z,1,28,24);
   pipe(wrist+axis*.01,wrist+axis*.041,.032,frame>=205?ebony:band,32,.037);
  }else{
   // The elbow stays out to the side as the wrist rolls about the bit.
   float yaw=angle+(power?0:.33+.86*reset);
   V forearm(cosf(yaw),.07,sinf(yaw));
   form({wrist,wrist+forearm*.042,wrist+forearm*.17+Z*.035,wrist+forearm*.43+Y*.06},
        {.029,.036,.049,.061},knit,Y,1,34,30);
   pipe(wrist-X*.005,wrist+forearm*.027,.031,band,36,.036);
  }
  F=grip;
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
  screw(k,drive(k));
  F=back;
 }
}
