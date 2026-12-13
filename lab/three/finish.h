V orbit(V d){
 // Ray-sphere limb with multi-scale turbulence on the visible hemisphere.
 float x=d.x/max(.24f,-d.z),y=d.y/max(.24f,-d.z);
 float r=hypotf(x-.69f,y+2.51f),h=2.697f-r;
 float halo=expf(-abs(h)*53);
 if(h<0||d.z>0)return V(.001,.002,.006)+V(.05,.41,1.52)*halo;
 float u=x*2.1f,v=sqrtf(h)*3.46f;
 float a=fb(u*1.62,v*1.37,6),b=fb(u*4,v*4,8);
 u+=a*.46f+b*.09f;v+=b*.24f+a*.83f;
 float w=fb(u*3,v*4,9),m=fb(u*16,v*22,7);
 float dry=fb(61*u,69*v,6)*.19f+N(u*373,v*379)*.087f;
 float clouds=smooth(sat((w+.31f*m+dry-.75f)*5.8f));
 V c=mix(V(.009,.055,.162),V(.036,.22,.39),smooth(sat(a*2-.29)));
 c=mix(c,V(.8,1.03,1.27)*(.36f+.92f*m),clouds);
 float mist=expf(-h*6.1f);
 return c*1.17f+V(.07,.31,.8)*mist+V(.48,1.24,2.35)*halo;
}
void surfaces(int &k,V &c,V &n,V p){
 if(k==DECK){
  float g=fb(p.x*.69,p.z*.69),a=N(p.x*111,p.z*111);
  float wet=g+.044f*a;
  if(wet>.434f){
   n=(n+V(N(p.x*9,p.z*15)-.5,0,N(p.x*15,p.z*9)-.5)*.026).unit();k=MIRROR;c=V(.48,.51,.55)*sat((wet-.405f)*16);return;}
  c=c*(.32f+a*.91f)*(.27f+.94f*g);k=CONCRETE;
 }
 if(k<16||k>22)return;
 float u=p.x+p.z*abs(n.x)+p.y*.015,v=p.y+p.z*(.38f+abs(n.y));
 float a=fb(u*2.6,v*2.8),b=N(u*177,v*189),g=fb(u*9,v*8);
 float z=fb(u*14,v*1.19);
 if(k==OLD||k==RUST||k==ENAMEL){
  float f=a*.63f+.23f*g+.37f*z+.083f*b+sat(.37f-p.y)*.42f;
  float w=smooth(sat((f-(k==OLD?.64f:k==RUST?.575f:.736f))*24));
  c=mix(c*(.21f+.76f*b+.64f*a),k==OLD?V(.045,.043,.032):V(.21,.069,.019)*(.35f+g),w);
  if(k==OLD)c=c*(.31f+.86f*z);
  k=PLAIN;
 }else if(k==ALLOY){c=c*(.62f+.58f*N(u*2,v*512)+.21f*b);k=METAL;}
 else {
  float s=sin(u*1105)*sin(v*1289);
  c=c*(.65f+.22f*g+.41f*b+.11f*s);k=PLAIN;
 }
 n=(n+V(g-.5,b-.5,z-.5)*.11f).unit();
}
