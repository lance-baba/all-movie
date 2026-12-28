// Quarter-round perimeter, extruded on the local Z axis.
void slab(V p,float w,float h,float depth,float r,M m){
 auto edge=[&](int i){
  int j=(i%52)/13;
  float a=(j+(i%13)/12.f)*PI*.5f;
  return p+V((j==0||j==3?1:-1)*(w*.5-r)+r*cos(a),(j<2?1:-1)*(h*.5-r)+r*sin(a),0);
 };
 V d=Z*(depth*.5);
 for(int i=0;i<52;i++){
  V a=edge(i),b=edge(i+1);
  quad(a-d,b-d,b+d,a+d,m);
  tri(p+d,a+d,b+d,m);tri(p-d,b-d,a-d,m);
  pipe(a+d,b+d,.0016,m,8);
 }
}
void board(int i){
 auto f=pose({.726+.176*i,.912,-1.897+.077*i},i?-.08:.04,-.102);
 M m=i?kOak:M(0xd39a60,OAK);
 float h=i?.259:.344;
 slab(Y*h*.5,.243,h,.031,.039,m);
 slab(Y*(h+.044),.066,.131,.029,.031,m);
 V q=Y*(h+.074)+Z*.015;
 pipe(q,q+Z*.001,.012,ebony,32);ring(q+Z*.002,X,Y,.012,.0014,brass);
 for(int j=0;j<7;j++)box({-.09+.03*j,h*.51,.01565},{.0012,h-.025,.0004},m.scale(.56));
 for(int j=0;j<28;j++){
  float x=.046*sin(28*j),y=h*.51+.07*sin(j*12);
  pipe({x-.045,y,.0159},{x+.038,y+.051*sin(j*9),.0159},.00033,m.scale(1.31),5);
 }
 F=f;
}
void utensils(V at){
 auto f=place(at);
 home::lathe({{0,0},{.069,0},{.077,.01},{.081,.151},{.083,.16},{.08,.165},{.074,.165},{.072,.017},{0,.017}},porcelain);
 for(float h:{.023f,.029f,.153f,.161f})ring(Y*h,X,Z,.077+.026*h,.0019,jade,80);
 for(int i=0;i<6;i++){
  V u=turn(i*2.4),q=Y*(.303+.054*sin(i*4))+u*.118;
  V dir=(q-Y*.02).unit();
  pipe(u*.003+Y*.019,q,.0085,kOak,24);
  pipe(q-dir*.032,q,.0095,gilt,24);
  V x=dir.cross(Z).unit();
  auto a=place(q,x,dir,x.cross(dir));
  if(i%3==0){
   slab(Y*.042,.071,.103,.009,.016,jade);
   for(int k=-1;k<=1;k++)slab({.015*k,.052,.005},.006,.051,.002,.003,ironK);
  }else if(i==4){
   for(int k=0;k<6;k++){
    V axis=turn(k*PI/6);
    auto pt=[&](float t){return Y*(.067-.067*cos(t))+axis*(.03*sin(t)*(.76-.28*cos(t)));};
    for(int j=0;j<48;j++)pipe(pt(j*TAU/48),pt((j+1)*TAU/48),.0013,steel);
   }
  }else{
   oval(Y*.043,{.028,.053,.011},ashWood,40);
   oval(Y*.049+Z*.006,{.022,.039,.006},kOak,40);
  }
  F=a;
 }
 F=f;
}
