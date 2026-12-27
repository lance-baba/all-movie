// A narrow insulated bottle with a quick-opening half turn thread.
const M lidPaint(0xf7e4bd,ENAMEL), ocean(0x06726e,ENAMEL), lip(0xa7b7b4,METAL),tomato(0xce3d24,ENAMEL), mark(0xffce6d,ENAMEL);
void bottle(V center){
 auto old=place(center-Y*72);
 home::lathe({{0,1},{31,1},{35,1.5},{37,3},{38,7},{38,133},{37.9,139},{37,144},{35,148},
              {30,153},{25,157},{24,160},{24,165},{21,165},{21,154},{30,140},{32,127},{32,10},{0,10}},ocean,96);
 ring(Y*9,X,Z,37.5,1.1,lip,88);
 ring(Y*128,X,Z,37.5,1.1,mark,88);
 ring(Y*135,X,Z,37.6,.66,mark,88);
 home::lathe({{24,159},{24.4,165},{24.4,184},{24,185},{21.5,185},{21,184},{21,159}},lip,96);
 ring(Y*161,X,Z,24.5,1.2,lip,84);
 ring(Y*184,X,Z,22.8,1.5,lip,84);
 for(int j=0;j<2;j++){
  V last;
  for(int i=0;i<=66;i++){
   float u=i/66.f,a=u*PI*1.08+j*PI;
   V v=V(cosf(a)*24.6,172+7.5*u,-sinf(a)*24.6);
   if(i)pipe(last,v,1.14,lip,8);
   last=v;
  }
 }
 // Printed three-leaf emblem on the front.
 for(int i=-1;i<=1;i++){
  float x=i*7;
  auto layer=place({x,102-abs(i)*6,sqrtf(38*38-x*x)},X*.83-Y*(i*.55),Y*.83+X*(i*.55),Z);
  oval(V(0),{3.55,8,.75},mark,24);
  F=layer;
 }
 F=old;
}
void lid(V center,float angle){
 auto old=pose(center,angle*PI/180,0);
 home::lathe({{26.5,-18.5},{29.1,-18.5},{29.7,-17},{29.7,13},{29,16},{27,18},{24,18.5},
             {0,18.5},{0,12.5},{26,12.5},{26,-17},{26.5,-18.5}},tomato,96);
 for(int i=0;i<48;i++){
  V p=disk(TAU*i/48)*29.45;
  pipe(p-Y*12,p+Y*11,.64,M(0xe05831,ENAMEL),8);
 }
 ring(-Y*14.1,X,Z,29.72,.47,mark,80);
 ring(Y*18.41,X,Z,22.5,.46,M(0xf27a48),72);
 // Offset marker and a matching radial stripe show direction and retained rotation.
 oval({0,18.54,15},{4.3,.4,4.3},lidPaint,24);
 pipe(V(0,18.56,0),V(0,18.56,14),1.48,lidPaint,12);
 pipe(V(0,-12,29.8),V(0,12,29.8),1.9,lidPaint,12);
 F=old;
}
