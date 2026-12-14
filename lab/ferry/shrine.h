// White chrysanthemums with individual recurved petals and angled sepals.
void bloom(V p,V normal,float r){
 V a=ortho(normal),b=normal.cross(a);
 for(int j=0;j<6;j++){
  int count=19-j*2;
  for(int i=0;i<count;i++){
   float t=TAU*(i+R(-.18,.18))/count+j*.427;
   V u=a*cosf(t)+b*sinf(t),w=u.cross(normal);
   float len=r*(1-.126*j)*R(.88,1.1),bend=R(-.17,.15)+.128*j;
   M m=M(0xfff7de,IRONPLATE).scale(R(.72,1.25));
   skin(3,6,m,[&](float x,float y){
    float z=(x-.5)*2;
    float arc=.058*z*z+.13*sinf(y*PI)+bend*y+.057*sq(y)*j;
    return p+u*(len*(.11+.88*y))+w*(len*.194*z*sqrtf(max(0.f,1-sq(y-.35)-.122f*y)))+normal*(len*arc);
   });
  }
 }
 oval(p+normal*(.273*r),V(.192*r),golden,16,.078);
}
void flowers(V base,float tilt){
 for(int i=0;i<10;i++){
  V d=V(tilt+R(-.24,.24),R(.56,1),R(.16,.48)).unit();
  V tip=base+d*R(.29,.617);
  pipe(base,tip,.003,M(0x395421,BOARD));
  for(int j=0;j<5;j++){
   V k=mix(base,tip,R(.23,.82));
   V v=(disk(R(0,TAU))+d*.77).unit(),a=v.cross(d).unit();
   M m=M(0x38491c,BOARD).scale(R(.66,1.1));
   skin(5,12,m,[&](float x,float y){
    return k+v*(.128*y)+a*((x-.5)*.077*sin(PI*y)*(.83+.22*sinf(y*48)))+Y*(.029*sinf(y*PI)+.023*sq(x-.5));
   });
  }
  bloom(tip,(Z+Y*R(-.25,.87)+X*R(-.8,.8)).unit(),R(.052,.083));
 }
}
void monument(){
 rig[0]={{1.116,1.207,2.966},{-.126,.841,.199},44,.023,.847};
 rig[1]={{-1.195,1.465,3.764},{.081,.814,.245},45,.022,.949};
 box({0,-.32,-.084},{8.14,.64,4.8},tar);
 box({0,.112,0},{2.287,.224,.95},grainy);
 box({0,.256,0},{2.138,.089,.843},grainy);
 box({0,.859,-.08},{1.83,1.162,.459},grainy);
 box({0,1.433,-.079},{1.871,.081,.51},grainy);
 // Dark weathered copper tablet, bevels along the perimeter, fasteners and pale inlay.
 M bronzeplate(0x483824,IRONPLATE),gold(0xd4a975,NICKEL);
 box({0,.883,.16},{1.516,.87,.041},bronzeplate);
 for(int s:{-1,1}){
  box({0,.883+s*.391,.184},{1.436,.009,.008},gold);
  box({s*.716,.883,.184},{.009,.785,.008},gold);
  for(int t:{-1,1}){
   box({s*.683,.883+t*.356,.184},{.052,.004,.008},gold);
   box({s*.658,.883+t*.333,.184},{.004,.049,.008},gold);
   pipe({s*.691,.883+t*.368,.179},{s*.691,.883+t*.368,.197},.014,brass,16);
  }
 }
 V fontTint(.91,.787,.483);
 label(31,{0,1.114,.184},.963,.134,M(fontTint));
 label(32,{0,.891,.184},1.206,.16,M(fontTint));
 label(36,{0,.643,.184},.886,.066,M(fontTint));
 for(int s:{1,-1}){
  V v(s*.85,.313,.384);
  pipe(v-Y*.014,v+Y*.153,.071,green,32,.084);
  ring(v+Y*.153,X,Z,.084,.004,nick,36);
  flowers(v+Y*.064,s*.367);
 }
 V a(-.552,.305,.313);
 pipe(a,a+Y*.108,.054,red,28);
 oval(a+Y*.103,{.049,.012,.049},warm,22);
 lamp(a+Y*.136,{.261,.076,.017},Y,-.34,.038);
 lamp({-.947,1.993,1.087},{2.37,1.427,.678},{.36,-.91,-.614},.31,.073);
 lamp({1.219,1.686,.914},{1.08,1.723,2.31},{-.22,-.571,-1},.14,.35);
 sea(-1.387);
 rail({-4,0,-1.319},{4,0,-1.319},.869,1.013);
 for(int i=0;i<3;i++)marker({-2.718+i*3.74,0,-1.786},true);
 Frame start=place({-16,0,-16},disk(.58),Y,disk(.58).cross(Y));
 hull();F=start;
}
