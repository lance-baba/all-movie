// A replaceable roller cartridge. Origin = centre of drum, X = axle, +Z = away from coat.
constexpr float radius=.039f, width=.132f;
const M ink(0x117571,METAL),edge(0xe0d7bb,LINEN);
void roller(){
 const float w=width/2;
 pipe(-X*w,X*w,radius,ivory,148);
 for(float side:{-1.f,1.f}){
  V p=X*(side*w);
  for(float r:{.036f,.033f,.031f,.026f,.021f})ring(p,Y,Z,r,.00022,edge,90);
  pipe(p,p+X*(.002*side),.0175,ink,80);
  ring(p+X*(.002*side),Y,Z,.017,.001,gilt,64);
  pipe(p+X*(.002*side),p+X*(.003*side),.012,iron,60);
  pipe(p+X*(.003*side),p+X*(.005*side),.008,chrome,48);
  ring(p+X*(.005*side),Y,Z,.004,.0007,brass,48);
 }
 // Oblique perforation on tear-off layer.
 for(int j=0;j<38;j++){
  auto cut=[&](float k){
   float t=k/38.f,a=t*.85-.95;
   return V((2*t-1)*w,radius*sin(a),radius*cos(a));};
  pipe(cut(j),cut(j+.71),.00025,0xb89465,6);
 }
 V p(w+.024,0,0),q=p+V(0,-.020,.054);
 pipe(X*w,p,.005,chrome,20);
 pipe(p,q,.005,chrome,20);
 oval(p,.005,chrome,24);oval(q,.005,chrome,24);
 pipe(q,q+X*.04,.005,chrome,20);
 q=q+X*.016;
 pipe(q,q+X*.019,.013,brass,44);
 pipe(q+X*.014,q+X*.149,.019,ink,60);
 for(int i=0;i<5;i++)ring(q+X*(.017+.004*i),Y,Z,.019,.00068,gilt,64);
 ring(q+X*.148,Y,Z,.019,.00084,gilt,64);
 oval(q+X*.148,{.008,.019,.019},ink,48);
}
