namespace aqua {
void stone(V o,V scale,int n){
 float key=R(-60,60);
 auto point=[&](float a,float b){
    V q=disk(a)*cos(b)+Y*sin(b);
    float rough=fractal(q*1.71+V(key,0,0),5);
    auto flat=[](float f){return copysignf(powf(abs(f),.69),f);};
    q=V(flat(q.x),flat(q.y),flat(q.z));
    q.x+=q.y*.23;
    return o+q*scale*(1+.30*rough);
 };
 vector<V> old(n+1);
 for(int j=0;j<=n;j++){
   V last,prior;
   for(int i=0;i<=n;i++){
      V a=point((i%n)*TAU/n,PI*(j/(float)n-.5f));
      if(i&&j)quad(prior,old[i],a,last,M(0x625945,48));
      prior=old[i];old[i]=a;last=a;
   }
 }
}
void canyon(){
 seed=13281;
 for(int i=0;i<27;i++){
  V p(R(-27,27),pool+R(20,38),R(-49,-26));
  spur(p,R(5,12),45,42);mountainPine(p,R(5,15));
 }
 for(int i=0;i<19;i++){
   float x=R(-13,13),w=R(1,4);
   stone({x,pool+7,-14.3f},{w,10.8f+R(-.45,.44),4.3f},44);
 }
 for(int j:{-1,1})for(int i=0;i<25;i++){
   float z=R(-21,21),y=R(3,14);
   V p(j*R(12,20),pool+y-4,z);
   stone(p,{R(4,7),y+6,R(4,8)},54);
   for(int k=0;k<3;k++)mountainPine(p+Y*(y+4)+disk(k*2.4)*2,R(3,11));
 }
 for(int j:{-1,1})for(int i=0;i<100;i++){
   float z=R(-14,17),r=R(.35,2.64);
   V p(j*R(5.6,11),bed(z)+R(-.7,1.1),z);
   stone(p,V(1.3,.93,1)*r,22);
   if(i%7==0)cypress(p,R(2,6),i%4?0x788d30:0xbf6125);
 }
 for(auto b:rocks){
   stone({b.x,bed(b.z)-.17f,b.z},V(1,.86,1.05)*b.r,54);
 }
 for(int i=0;i<1150;i++){
   float z=R(-7,20);
   stone({R(-7,7),bed(z)-R(.6,1.49),z},V(1,.54,1)*R(.15,.88),9);
 }
 box({0,pool-4,0},{39,1,70},M(0x394338,48));
}
}
int gorge(int argc,char**argv){
 using namespace aqua;
 valley=true;T=3.72;scene=2;exposure=1.14;
 atmosphere({-.51,.79,-.36},{4.1,3.36,2.45},{.36,.49,.61},{.62,.74,.79},{.18,.32,.54},.012);
 canyon();commit();dev=rtcNewDevice("threads=3");beginLight();
 swap(sets[0],sets[2]);veil(T,0);rapids(T);swap(sets[0],sets[2]);motion();
 for(int i=3;i<argc;i++){
    int mode=atoi(argv[i]);
    if(mode==0)camera({2,67,13},{-.7,71.3,-7},-.015,.91);
    if(mode==1)camera({-1.04,65.9,11.81},{.84,62.56,4.25},.02,.93);
    atmospherePass();draw(atoi(argv[1]),atoi(argv[2]));
 }
 return 0;
}
