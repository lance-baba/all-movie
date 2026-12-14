// Tap energy dislodges grit. The closeup is five world units per metre.
void debris(vector<V>&pic,const vector<Tap>&depth,float t,float zoom,float pan,float tilt){
 for(float tap:{.25f,1.125f,2.125f,18.25f,19.125f,20.125f,37.125f,39.f}){
  float u=t-tap;if(u<0||u>.76f)continue;
  seed=1723+int(tap*800);R();R();
  for(int k=0;k<(setID==3?51:138);k++){
   float a=u-R(0,.061);V origin,vel;
   float radius=R(.00095,.0033);
   if(setID==1){
    float angle=R(.25,3.09);
    origin=disk(angle)*R(.238,.364)+Y*.302f;
    vel=disk(angle+R(-.67,.67))*R(.14,.47)+Y*R(.39,2.27);
   }else{
    origin={R(-.7,.74),R(1.05,1.21),R(1.49,2.63)};
    vel={R(-.21,.21),R(-.8,.1),R(-.18,.26)};
    a-=R(0,.21);radius*=1.34;
   }
   if(a<0)continue;
   for(int b=0;b<6;b++){
    float dt=a+b*.0026;
    V p=origin+vel*dt-Y*((setID==1?24.525f:4.905f)*dt*dt);
    if(p.y<(setID==1?.301:.08))continue;
    auto v=lens.project(p);
    float x=H*(1+(v.x-pan)*zoom),y=H*(.5-(v.y-tilt)*zoom);
    if(x<3||y<3||x>=W-3||y>=H-3)continue;
    int point=int((.5f-v.y)*H)*W+int((1+v.x)*H);
    if(point<0||point>=W*H||depth[point].depth+.018<(p-eye).len())continue;
    float r=clamp(radius*H/(v.z*lens.scale),.62f,2.26f);
    V c=setID==3?V(.22,.19,.15):shot==10?V(.51,.47,.34):V(.54,.295,.135);
    if(k%3==0)c=c*.048;
    for(int j=(int)y-2;j<=(int)y+2;j++)for(int i=(int)x-2;i<=(int)x+2;i++)
     pic[j*W+i]=mix(pic[j*W+i],c,.26f*sat(1.28f-(sq(x-i)+sq(y-j))/(r*r)));
   }
  }
 }
}
