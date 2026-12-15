// Animated white egrets. The shoulder leads the wrist, the outer feathers trail.
void egret(float phase,float strength){
 M snow(0xfffcee),grey(0xdddacc);
 oval({0,0,0},{.106,.108,.324},snow,16);
 oval({0,.04,-.21},{.09,.106,.188},snow);
 oval({0,.109,-.313},{.044,.073,.095},snow);
 oval({0,.162,-.38},{.049,.06,.097},snow);
 pipe({0,.161,-.43},{0,.147,-.64},.023,M(0xdd9b26),7,.001);
 for(int side:{-1,1}){
 oval({side*.043f,.175,-.418},V(.009),iron,6);
 pipe({.036f*side,-.036,.16},{.05f*side,-.083,.568},.011,iron,5,.006);
 for(int i=-2;i<=2;i++){
 V q(.038f*i,.039,.42-.009f*abs(i));
 tri({0,.045,.11},q-X*.032,q+X*.032,grey);}
 auto wing=[&](float x,float v){
 float a=.17+.68*strength*sinf(phase);
 float b=-.025+.84*strength*sinf(phase-.89);
 float u=min(x,.43f),w=max(0.f,x-.43f);
 float h=u*sinf(a)+w*sinf(b)-w*w*.76;
 float r=u*cosf(a)+w*cosf(b);
 float chord=.34f-.21f*step(.58,1,x);
 return V(side*(.041+r),.048+h-.068*v*v+.024*sinf(PI*v),-.135-.075*sinf(PI*x)+w*.39+v*chord);
 };
 for(int i=0;i<21;i++){
 float x=i*.042f,z=x+.042f;
 for(int k=0;k<3;k++)quad(wing(x,k*.21),wing(z,k*.21),wing(z,k*.21+.21),wing(x,k*.21+.21),snow);
 V a=wing(x,.45),b=wing(z,.45),tip=wing(z+.127*step(.4,.86,x),1);
 V l=wing(x+.09*step(.41,.86,x),.93);
 quad(a,b,tip,l,i%2?snow:grey);
 tri(l,tip,tip+V(-side*.027f,-.013,.039),snow);
 }}
}
void birds(float t,int W,int H,vector<unsigned char>&buf,V f,V a,V b,float scale){
 if(t<13||t>39&&t<48)return;
 Mesh &m=sets[2];m.tri.clear();m.mat.clear();seed=611;swap(sets[0],m);
 for(int i=0;i<(t<40?1:9);i++){
 auto position=[&](float r){
 float k=i?(i%2?1:-1)*((i+1)/2):0;
 float dist=5.7+1.66*sin(.94*r)+1.66*abs(k);
 float s=12*r+dist;
 if(t<40){
 return route(s)+V(1.32*sinf(.96*r)+12*(1-step(13,15.6,r))+24*step(34.3,39,r),.19+.37*cosf(r*1.8)+3*step(35,39,r),0);}
 float enter=step(48+i*.43,51+i*.53,r);
 return route(s)+V(2.02*k+1.4*sinf(.86*r+i)+(k<0?-21:21)*(1-enter)+k*3*step(56,61,r),.65+.36*sinf(2*r+i)+1.21*sin(i*1.84)*step(51,56,r)-5.1*step(52,60,r),0);
 };
 V o=position(t),dir=(position(t+.04)-position(t-.04)).unit();
 V right=dir.cross(Y).unit(),up=right.cross(dir);
 float bank=.21*sin(t*.99+i);
 right=right*cosf(bank)+up*sinf(bank);up=right.cross(dir);
 if((o-eye).dot(f)<1||abs((o-eye).dot(a))>(o-eye).dot(f)*scale+2)continue;
 Frame old=place(o,right,up,-dir);egret(t*(15.37+.14*i)+1.94*i,.077+.85*step(-.28,.48,sinf(2.07*t+i)));F=old;
 }
 swap(sets[0],m);if(m.tri.empty())return;
 vector<float> depth(W*H,1e6);
 auto screen=[&](V p){
 V d=p-eye;float z=d.dot(f);
 return V((1+d.dot(a)/(scale*z))*W*.5f,(H-d.dot(b)*W/(scale*z))*.5f,z);};
 for(int i=0;i<m.tri.size();i++){
 auto &s=m.tri[i];V A=screen(s.a),B=screen(s.b),C=screen(s.c);
 V u=B-A,v=C-A;
 float den=u.x*v.y-u.y*v.x;
 if(abs(den)<.00001)continue;
 V n=(s.b-s.a).cross(s.c-s.a).unit();if(n.dot(f)>0)n=-n;
 float lum=.44+.54*sat(n.y)+.84*abs(n.dot(sun));
 V co=m.mat[i].c*V(lum,lum*.982,lum*.95+.12);
 int x0=max(0,int(min({A.x,B.x,C.x}))),x1=min(W-1,int(max({A.x,B.x,C.x})));
 int y0=max(0,int(min({A.y,B.y,C.y}))),y1=min(H-1,int(max({A.y,B.y,C.y})));
 for(int j=y0;j<=y1;j++)for(int h=x0;h<=x1;h++){
 float dx=h+.5f-A.x,dy=j+.5f-A.y;
 float r=(dx*v.y-dy*v.x)/den,l=(dy*u.x-dx*u.y)/den;if(r<0||l<0||r+l>1)continue;
 int ix=j*W+h;float z=A.z+u.z*r+v.z*l;
 if(depth[ix]<=z)continue;
 V D=s.a+(s.b-s.a)*r+(s.c-s.a)*l-eye;
 if(blocked(eye,D.unit(),D.len()))continue;
 depth[ix]=z;int off=ix*3;
 for(float w:{co.x,co.y,co.z})buf[off++]=255*sqrtf(film(w));
 }}
}
