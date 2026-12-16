// Coordinates relative to the apartment floor, in metres.
const M cord(0xe13218), knit(0xb02436,WOOL), sea(0x136873,SATIN), postal(0x143452,WOOL), kraft(0xc18a53), tape(0xd9a05c,SATIN);
void actor(int id){
 bool dad=id==1,mom=id==2,post=id==3;
 M cloth=dad?M(0x255854,WOOL):mom?knit:post?postal:suit;
 form({Y*.61,Y*.95,Y*1.2,Y*1.391,Y*1.445,Y*1.501,Y*1.527},{.175,.19,.163,.211,.21,.146,.052},cloth,X,.69,54,64,.002);
 pipe(Y*1.49+Z*.046,Y*1.651+Z*.046,.056,flesh,32);
 pipe(Y*1.482+Z*.046,Y*1.535+Z*.046,.074,post?M(0xffae18):ivory,40,.065);
 if(dad||post){
  for(int s:{-1,1})tri({s*.067,1.531,.085},{s*.081,1.439,.151},{0,1.498,.15},ivory);
  for(int k=0;k<3;k++)oval({0,1.418-.068*k,.144-.011*k},{.007,.007,.005},gilt);
 }
 if(mom)for(int i=-11;i<=11;i++)oval({.009*i,1.374+.00076*i*i,.151-.00014*i*i},{.006,.006,.006},ivory,16);
 if(!id)for(int s:{1,-1}){
  stroke3({s*.066,1.507,.094},{s*.19,1.468,.121},{s*.03,1.43,.157},.023,lapel,.036);
  pipe({s*.052,1.447,.161},{s*.048,1.304,.15},.0034,ivory);
 }
 if(post){
  box({0,1.39,.147},{.31,.03,.004},0xffae18);
  box({.103,1.354,.15},{.084,.057,.006},cream);
  box({.1,1.363,.154},{.056,.012,.002},postal);
  box({.1,1.344,.154},{.04,.006,.002},postal);
 }
 player(id);
}
int colors[]={0xff3942,0xffae16,0x2ccfc4,0xffddd2,0xef6091};
void balloon(V p,float r,int k){
 oval(p,{r,1.07*r,r},M(colors[k%5],SATIN),36);
 for(int j=0;j<2;j++){
 auto f=pose(p,-.52+.19*j,-.48,0);
 oval(Z*(1.011*r),{r*(j?.038:.078),r*(j?.085:.165),.019*r},M(0xffede2,LIGHT),14);F=f;
 }
}
void party(){
 float q=ramp(3.32,4.08);
 for(int s:{-1,1}){
 grid([&](float a,float b){return V(s*(.95*q+(1.5-.95*q)*a),b*2.55,.46+.045*sin(a*79));},M(0x17636a,WOOL),220,5);
 pipe({s*.69,.01,0},{s*.69,1.24,0},.02,brass);
 }
 for(int j=0;j<22;j++){
 float a=PI*j/22,b=PI*(j+1)/22;
 pipe({.69*cos(a),1.24+.69*sin(a),0},{.69*cos(b),1.24+.69*sin(b),0},.021,brass);
 }
 for(int i=0;i<28;i++){
 float a=(i-6)*PI/15;
 V p=i<6?V(.69,.16+.18*i,0):i>21?V(-.69,1.24-.18*(i-21),0):V(.69*cos(a),1.24+.69*sin(a),0);
 if(i>8+4*int(5*ramp(17.46,19.12)))continue;
 for(int j:{-1,1})balloon(p+V(.107*cos(a)*j,.107*sin(a)*j,.05*j*(i%2?1:-1)),.116,(i*3+j+5)%5);
 balloon(p+Z*.157,.079,i+2);
 }
 for(int i=-5;i<=4;i++){
 V p={.135*i,1.29+.008*i*i,.015},b={.135*(i+1),1.29+.008*(i+1)*(i+1),.015};
 pipe(p,b,.006,brass);tri(p,b,(p+b)*.5-Y*.154,colors[i+5<5?i+5:i]);
 }
 box({0,.44,0},{.83,.085,.57},oak);
 for(int s:{-1,1})box({s*.34,.22,0},{.08,.44,.38},walnut);
 for(int i=0;i<2;i++){
 pipe(Y*(.48+i*.159),Y*(.64+i*.159),.235-i*.075,ivory,48);
 pipe(Y*(.5+i*.159),Y*(.54+i*.159),.236-i*.075,colors[4],48);
 for(int j=0;j<13;j++)oval(turn(j*TAU/13)*(.217-i*.075)+Y*(.64+i*.159),{.026,.03,.026},ruby);
 }
 for(int i=-2;i<=2;i++){
 pipe({i*.05,.8,0},{i*.05,.96,0},.012,colors[i+2]);
 oval({i*.05,.99,0},{.013,.031,.013},M(0xffac21,LIGHT));
 }
}
void pump(V p,float push){
 auto f=pose(p,0,0);
 M blue(0x1288cf,SATIN),red(0xff501f,SATIN);
 box({0,.06,0},{.198,.11,.128},blue);
 for(int s:{-1,1}){
 pipe({s*.098,.005,0},{s*.098,.115,0},.064,blue,36);
 box({s*.09,.005,0},{.055,.01,.076},iron);
 pipe({s*.038,.109,-.035},{s*.038,.162,-.035},.009,red);
 }
 pipe({-.038,.162,-.035},{.038,.162,-.035},.01,red);
 for(int i=-5;i<6;i++)box({.012*i,.06,.064},{.006,.05,.003},iron);
 pipe({-.094,.115,0},{-.094,.144,0},.031,red,28,.019);
 pipe({-.094,.144,0},{-.094,.19-.013*push,0},.012,ivory,28,.008);
 oval({.094,.063,.064},{.011,.011,.004},push>.5?M(0x77ff68,LIGHT):iron);
 stroke3({.131,.03,-.04},{.26,0,-.1},{.61,0,-.17},.004,iron,.004);
 F=f;
}
void grip(V p,int s){
 oval(p+X*(s*.041),{.038,.038,.029},flesh,22);
 for(int i=0;i<4;i++){
 V a=p+Y*(.026-.015*i)+X*(s*(.042+.004*i));
 stroke3(a,a+Z*.04-X*(s*.029),a+Z*.016-X*(s*.053),.009,flesh,.007);
 }
 stroke3(p+X*(s*.04)-Z*.015,p-Z*.035+Y*.02,p+Y*.023,.013,flesh,.009);
}
void action(){
 if((t>=40/12.f&&t<5.5)||(t>=17.5&&t<19.75)){party();return;}
 box({0,1.01,.43},{1.7,.06,.53},oak);
 if(t>=19.75){
 actor(0);
 float snatch=ramp(20.54,21.14),reach=span(19.79,20.56,20.82,21.46);
 V p(.07-.099*snatch,1.04+.21*snatch+.009*beat(22.58,.19),.413-.139*snatch);
 pump(p,0);
 // The mother's sleeve enters on the same side as the pump in the opening.
 V hand(.55-.475*reach,1.198+.023*(1-reach),.411);
 form({hand+X*.062,hand+V(.157,.019,.01),hand+V(.52,.109,.05)},{.031,.048,.069},knit,Y);
 grip(hand,1);
 for(int s:{-1,1}){
 V h=p+V(s*(.128+.078*(1-ramp(20.18,20.59))),.066,.036);
 V elbow(s*.232,1.089+.089*snatch,.176);
 form({V(s*.167,1.433,0),elbow+Y*.076,elbow,h+V(s*.058,-.008,-.036),h+X*(s*.038)},{.065,.06,.057,.039,.029},suit,Y);
 grip(h,s);
 }
 return;
 }
 if(t>=11){
 int k=t<14?2:t<184/12.f?0:t<16.5?1:4;
 float start=k==2?11:k==0?14:k==1?184/12.f:16.5;
 float end=k==2?14:k==0?184/12.f:k==1?16.5:17.5;
 float press=start+(k==2?.71:.14);
 float down=ramp(start,press),on=ramp(press-.04,press+.09),grow=ramp(press,end-.05);
 V base(.094,1.04,.39),a(0,1.04+.17-.013*on+.093*(1-down),.39);
 pump(base,on);
 float r=.019+(k==4?.238:.159)*grow;
 pipe(a-Y*.015,a+Y*(.05+.22*r),.013,colors[k],28,.01+.42*r);
 balloon(a+Y*(.042+1.03*r),r,k);
 grip(a,1);
 form({a+X*.06,a+V(.15,-.01,.06),a+V(.36,.036,.13)},{.026,.047,.067},flesh,Y);
 return;
 }
 actor(0);
 float lower=ramp(1.04,1.56),out=ramp(2.37,3.1),back=ramp(7.1,7.96);
 int col=0;
 if(t>=5.5){
 col=t<6.75?1:4;
 lower=ramp(8,8.37);back=1.42*ramp(9.71,10.6);
 }
 V a(-.098*lower,1.604-.332*lower,.135+.152*lower);
 float r=.025+.094*ramp(0,1.15);
 if(t>=5.5)r=.021+(col==1?.085*ramp(5.5,6.7):.035*ramp(6.76,7.25)+.042*ramp(7.5,8.15));
 V dir=V(-.12-.27*lower,-.33+.65*lower,1).unit();
 pipe(a,a+dir*.083,.011,colors[col],26,.037);
 balloon(a+dir*(.05+r),r,col);
 grip(a+dir*.032,-1);
 form({{-.174,1.43,0},{-.237,1.196,.16},a+V(-.104,-.103,.027),a+V(-.067,-.032,.032)},{.064,.06,.042,.029},suit,X);
 V base(.153+.296*(1-ramp(1.35,1.98)+out-back),1.04,.415);
 if(t>5.5)base.x-=.186*(1-ramp(9.71,10.6));
 pump(base,0);
 V h=base+V(t<5.5?-.196:.009,t<5.5?.072:.152,t<5.5?.039:-.032)+V(.12,.085,-.225)*(1-ramp(1.88,2.35)+ramp(3,3.32)-ramp(9.35,9.74));
 form({{.17,1.43,0},{.237,1.136,.12},h+V(.04,0,-.067),h},{.067,.064,.047,.026},suit,Y);
 grip(h,1);
}
