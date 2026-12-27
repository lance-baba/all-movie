void tool(const Pair&p,int k){
 if(!k){bottle(p.left.center);lid(p.right.center,p.ctrl.x);return;}
 if(k==1){
  V h=p.right.center,e=h-V(0,150,138);
  box(e+Y*50,{2,100,130},lip);
  box(e+V(0,94,97),{12,12,76},lip);
  pipe(h-Y*60,h+Y*60,20,ocean,40);
  ring(h+Y*54,X,Z,20,1.7,mark,48);
  ring(h-Y*53,X,Z,20,2,lip,48);
  for(int j=0;j<4;j++){
   V a( j==0?-80:j==1?p.ctrl.x:j==2?p.ctrl.y:p.ctrl.z,38,0);
   V d=X*(j?7.5f:80.f);
   pipe(a-d,a+d,38,M(0x47863d),48);
   for(int s:{-1,1}){
    V b=a+(d+X*.08)*s;
    oval(b,{.17,35,35},M(0xd9e996),44);
    for(int z=0;z<9;z++)oval(b+V(.25*s,13*cos(z*.698),13*sin(z*.698)),{.25,3,3},M(0xfdf3c3),12);
   }
  }
 }else if(k==2){
  float y=p.left.center.y-84;
  for(int j:{-1,1}){
   V a(157*j,y,0);
   pipe(a+Y*12,a+Y*156,38,ocean,48);
   pipe(X*(157*j),a+Y*13,17,lip,28);
   ring(a+Y*148,X,Z,38,1.5,mark,48);
   box(V(106*j,y+10,0),{104,18,12},lip);
  }
  for(float r:{11.f,54.5f}){
   auto q=place(Y*y);float b=r<20?1:2.5;
   home::lathe({{r-b,0},{r+b,0},{r+b,20},{r-b,20},{r-b,0}},lip,64);F=q;
  }
  pipe(Y*1,Y*91,10,fruit,24);
  for(int i=0;i<8;i++){
   auto q=pose(V(0,y+9,0),i*PI/4,0);box(X*32,{40,18,1},lip);F=q;
   auto m=pose(Y*46,(i+.5)*PI/4,0);place(X*p.ctrl.x);
   auto pt=[](float a,float v){float w=(v-.5f)*2.65f;return V(cos(a)*cos(w),sin(w),-sin(a)*cos(w))*46;};
   grid([&](float u,float v){return pt((u-.5f)*PI/4,v);},peel,10,22);
   for(int j:{-1,1})grid([&](float u,float v){V b=pt(j*PI/8,v);return mix(V(10.2,b.y,-4.2*j),b,u);},fruit,3,24);
   F=m;
  }
 }else{
  V c=p.left.center;
  pipe(c-Y*122,c+Y*122,38,ocean,64);
  pipe(c+Y*96,c+Y*122,38,tomato,64);
  for(float v:{-112.f,92.f,114.f})ring(c+Y*v,X,Z,38,1,mark,56);
 }
}
