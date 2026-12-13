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
  // Wheel traffic and a damp line along the pump plinth.
  float tracks=expf(-33*powf(fabs(p.x+1.28f)-.61f,2));
  float run=expf(-3.7f*powf(p.x-.59f+.26f*sin(p.z*1.77f),2));
  float wet=g+.045f*a+.109f*run-.051f*tracks+.046f*(fb(p.x*5,p.z*4)-.5f);
  c=c*(1-.35f*tracks);
  if(wet>.434f){
   n=(n+V(N(p.x*9,p.z*15)-.5,0,N(p.x*15,p.z*9)-.5)*.026).unit();k=MIRROR;c=V(.48,.51,.55)*sat((wet-.405f)*16);return;}
  c=c*(.32f+a*.91f)*(.27f+.94f*g);k=CONCRETE;
 }
 if(scene==2&&k==WOOD){
  float r=p.y+abs(n.y)*p.z;
  float a=fb(p.x*1.4,r*83+N(p.x*2,r*3)*4);
  c=c*(.55f+1.12f*a);
 }
 if(k==23){
  float x=p.x+p.z*.48,y=p.y+p.z*.14;
  float rib=.5+.5*sin(1535*x)*sin(1419*y);
  c=c*(.59f+.21f*rib+.29f*fb(x*16,y*15));
  k=PLAIN;return;
 }
 if(k<16||k>22)return;
 float u=p.x+p.z*abs(n.x)+p.y*.015,v=p.y+p.z*(.38f+abs(n.y));
 float a=fb(u*2.6,v*2.8),b=N(u*177,v*189),g=fb(u*9,v*8);
 float z=fb(u*14,v*1.19);
 if(k==OLD||k==RUST||k==ENAMEL){
  float f=a*.63f+.23f*g+.37f*z+.083f*b+sat(.37f-p.y)*.42f;
  // Gravity streaks descend from the joint bands, not from a screen texture.
  if(scene==3){
   float wallMoisture=expf(-p.y*1.43f);
   float vertical=fb(u*41,v*1.73);
   if(k==OLD){
    float seam=expf(-abs(p.y-2.69f)*27);
    f+=wallMoisture*.19f+seam*.078f+(.035f+.13f*wallMoisture)*(vertical-.5f);
    c=c*(1.f-.42f*wallMoisture);
   }else{
    for(int j=0;j<3;j++){
     float dx=p.x-1.68f-j*.26f,dz=p.z-.79f+j*3.55f;
     if(abs(dx)>1.12||abs(dz)>1.66)continue;
     float r=hypotf(dx,dz);
     if(r<.52f){
      float gap=9;
      for(float y:{1.68f,2.34f,4.4f,5.33f})if(y>p.y)gap=min(gap,y-p.y);
      float streak=fb(atan2f(dx,dz)*14,p.y*.95f);
      float strip=expf(-gap*1.96f)*sat((streak-.41f)*7);
      f+=.23f*strip;
      c=mix(c,V(.153,.049,.012),strip*.71f);
     }
     float rr=hypotf(dx,p.y-.98f);
     if(dz>.2&&dz<.54){
      float rim=sat(1-abs(rr-.642f)*48);
      f+=.147f*rim+.134f*sat(1-p.y);
     }
     if(dz>1.27&&abs(rr-.398)<.038){
      // Handle polished by hands, with patches of exposed substrate.
      float polish=smooth(sat((a+.43f*b-.61f)*6));
      c=mix(c,V(.19,.14,.085),polish*.83f);
      if(polish>.83f){k=METAL;return;}
     }
    }
   }
  }
  float w=smooth(sat((f-(k==OLD?.64f:k==RUST?.575f:.736f))*24));
  c=mix(c*(.21f+.76f*b+.64f*a),k==OLD?V(.045,.043,.032):V(.21,.069,.019)*(.35f+g),w);
  if(k==OLD)c=c*(.31f+.86f*z);
  k=PLAIN;
 }else if(k==ALLOY){float mark=fb(u*1.34f,v*317);
  float hair=sat((N(u*8,v*642)-.89f)*17)*sat((a-.53f)*11);
  c=c*(.68f+.48f*mark+.16f*b+.31f*hair);
  if(scene==4)c=c*(1-.25f*sat((.53f-a)*4));
  k=METAL;}
 else {
  float s=sin(u*1105)*sin(v*1289);
  c=c*(.65f+.22f*g+.41f*b+.11f*s);k=PLAIN;
 }
 n=(n+V(g-.5,b-.5,z-.5)*.11f).unit();
}
