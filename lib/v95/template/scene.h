// Technical swatch set only. Replace the courtyard for an actual picture.
void buildSet(){
 using namespace finish;
 scene=2; stepSize=.45f; seed=925;
 sun=V(-.82f,.76f,-.39f).unit(); exposure=.81f;
 box({0,-.51,0},{34,.4,30},concrete);
 for(int sign:{-1,1}){
  float x=sign*3.45f;
  for(int n=-8;n<8;n++){
   box({x,-.09f,n+.5f},{3.7,.38,.986},limestone.scale(R(.68f,.91f)));
   box({sign*1.62f,.11f,n+.5f},{.26,.11,.996},slate);
  }
  for(int i=-2;i<=2;i++){
   float z=3*i;
   box({x,1.75,z},{.42,3.3,.5},concrete);
   box({x,.26,z},{.58,.32,.63},slate);
   box({x,3.24,z},{.57,.15,.68},ash);
  }
  box({x,3.52,0},{3.92,.32,14},concrete);
  box({sign*1.5f,3.53,0},{.10,.37,14.1},bronze);
  for(int i=-19;i<=19;i++)box({x,3.32,i*.35f},{3.65,.11,.074},ash);
 }
 water({0,0,0},3.10f,16);
 for(int j=0;j<4;j++)box({0,.13f*j,-5.1f-j*.52f},{3.2,.24,.51},limestone);
 box({0,2,-7.55},{11.1,4,.26},slate);
 for(int i=-4;i<=4;i++){
  float x=i*1.08f;
  panel({x,1.99,-7},X*1.05f,Y*2.69f,window);
  box({x-.54f,1.99,-6.95},{.055,2.81,.12},bronze);
 }
 for(float y:{.618f,3.357f})box({0,y,-6.975},{9.81,.06,.13},steel);
 for(int i=0;i<7;i++){
  pipe({1.25f,-.31f,3.f-.4f*i},{1.25f,1.02f,3.f-.4f*i},.021,bronze,12);
 }
 pipe({1.25f,1.02f,3.03f},{1.25f,1.02f,.57f},.037,bronze,16);
 for(int i=0;i<24;++i)bush({R(-7.2,-5.5),.11,R(-7,6)},R(.37,.72),0x657533);
}
