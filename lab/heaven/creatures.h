// The dragon follows a single travelling curve. Sections share vertices at joins.
V spineAt(float t,float distance){
  float x=-32*(t-9.4);
  float a=(x+distance);
  return V(a,59+9*sin(a*.057-.93*t+8.9)+.43*distance+5*sin(.61*t),-256+8*sin(a*.041+.86*t));
}
void riverDragon(float t){
 auto center=[&](float s){return spineAt(t,s);};
 auto axis=[&](float s){return (center(s+.14)-center(s-.14)).unit();};
 auto point=[&](float s,float theta,float factor){
  V v=axis(s),u=Y.cross(v).unit(),w=v.cross(u);
  float r=(3.83+.16*sin(s*.26))*powf(max(0.f,1-s/182),.74)*factor;
  return center(s)+(u*cos(theta)+w*sin(theta))*r;
 };
 const M ivory(0xe6d09d),jadeM(0x236269,METAL),whisker(0xdcad5c,METAL);
 for(int i=0;i<260;i++){
  float s=i*.7;
  for(int j=0;j<30;j++){
   float a=j*TAU/30,b=a+TAU/30;
   V l=point(s,a,1),m=point(s,b,1),r=point(s+.7,b,1),k=point(s+.7,a,1);
   bool belly=sin(a)<-.56;
   M scale=(belly?ivory:jadeM).scale(.6+.69*hash2(i,j));
   quad(l,m,r,k,scale.scale(.56));
   V u=point(s+.58,(a+b)*.5,1.064),tip=point(s+1,(a+b)*.5,1.027);
   tri(l,m,u,scale);tri(l,u,k,scale);tri(m,r,u,scale);
   tri(k,u,tip,scale.scale(1.58));tri(tip,u,r,scale);
   if(!belly&&j%4==0)pipe(k,tip,.026,whisker,4);
  }
  float power=1-s/182;
  if(i%2==0){
   V q=point(s,PI*.5,.93);
   curve(q,q+Y*power*3,q+Y*power*3+X*2,q+(Y*3.71+X*5)*power,.48*power,whisker,8);
   for(int j:{1,-1})for(int k=0;k<5;k++){
    V a=point(s,PI*.5+j*(.19+k*.085),.98);
    float h=.79+.53*hash2(i,k);
    curve(a,a+V(.86,2,j)*power,a+V(3,2.5,j*2)*power,a+V(6,2+sin(i*.17+t),j*2.5)*power*h,.32*power,M(0x8b4d23),6);
   }
  }
  if(i==22||i==98)for(int j:{-1,1}){
   V a=point(s,j>0?0:PI,.69),b=a+V(3,-5,j*5),c=b+V(-5,-3,j*1.5);
   curve(a,a-Y*3,b-X,b,1.39,jadeM,14,.68);curve(b,b-Y*3,c+Y,c,.99,ivory,14,.42);
   for(int k=-1;k<=1;k++)curve(c,c+Z*k,c+Z*k*1.7-X*2,c+Z*k*1.7-X*2-Y*2,.31,whisker,9);
  }
 }
 V z=axis(0),u=Y.cross(z).unit();
 Frame prev=place(center(0),u,z.cross(u),z);
 // Continuous transverse sections. The lower jaw opens about the back molar.
 float gape=.2+1.58*pulse(9.43,.82,t);
 auto muzzle=[&](int lower,float f,float a){
  float s=f*12.8f,g=ease(2,7,s),nose=pulse(10.84,1.47,s);
  float w=(4.08-.92*g+.33*nose+.24*pulse(4,1.63,s))*sqrtf(1-ease(10.86,12.81,s));
  float line=-1.91+.62*nose-.22*pulse(6.7,1.51,s);
  float h=lower?(.95+.36*(1-g)-.31*nose):(3.01-1.96*g+.38*nose);
  float y=lower?line-.18-h-gape*ease(3,12,s):line+h;
  float b=sin(a),x=cos(a);
  return V((lower?.88:1)*w*copysign(powf(abs(x),.87),x),
    y+h*copysign(powf(abs(b),.73),b)*sqrtf(1-ease(11.14,12.82,s)),-s);
 };
 for(int lower:{0,1})for(int i=0;i<92;i++)for(int j=0;j<64;j++){
  float a=TAU*j/64,b=TAU*(j+1)/64,f=i/92.f,h=f+1/92.f;
  float lip=sin(a)*(lower?1:-1);
  M m=lip>.81?M(0x562720):lower?ivory:lip>.32?M(0xb49b69):M(0x1d5257);
  quad(muzzle(lower,f,a),muzzle(lower,h,a),muzzle(lower,h,b),muzzle(lower,f,b),m.scale(.82+.29*hash2(i/2,j/2)));
 }
 oval({0,-2.31,-5.1},{2.76,1.04,3.1},M(0x3d201a),28);
 for(int j:{-1,1}){
  oval({j*1.87,1.07,-11.24},{.92,.39,.97},bronze,20);
  oval({j*1.87,1.23,-11.44},{.63,.32,.62},ebony,20);
  V eyeSide(j*3.94,.48,-4.23);
  oval(eyeSide,{.69,.83,1.19},ebony,30);
  oval(eyeSide+X*j*.33,{.57,.56,1.02},M(0xc37014),32);
  oval(eyeSide+X*j*.5-Z*.19,{.43,.41,.47},glow({2.22,.89,.124}),24);
  oval(eyeSide+X*j*.892-Z*.24,{.076,.38,.13},ebony,16);
  for(int i=0;i<12;i++){
   V a=muzzle(0,.457+.037*i,j==1?-.81:PI+.81);
   float l=.51+.68*pulse(9,1.24,i);
   curve(a,a-Y*l*.5,a-Y*l+Z*.1,a-Y*l+Z*.39,.21,ivory,9,.012);
  }
  for(int k=0;k<13;k++){
   V b(j*(3.1+.084*k),.62+.17*k,-6.18+.27*k);
   curve(b,b+V(.85*j,.5,1),b+V(2*j,2.8,2),b+V(2.3*j,1+sin(.42*k),6),.36,k%3?whisker:bronze,16);
  }
  for(int i=0;i<8;i++){
   float y=1.5+.23*i;
   V p(2.4*j,y,-6);
   curve(p,p+V(3*j,1,-1),{j*5.4,y+1,0},{j*(5.7+i*.53),y+3,5+i*.52},.53,whisker,13);
   V a(3.63*j,1-i*.54,-2.2);
   curve(a,a+V(2*j,0,1),a+V(5*j,-3,5),a+V(4*j,-2*sin(i+t),11+.61*i),.71,i%2?ivory:whisker,13);

  }
  V a(1.82*j,2.77,-1),b(4.68*j,8.96,10);
  curve(a,a+Y*4,b-Y*2,b+Y*3,.84,whisker,21);
  for(int i=0;i<4;i++){
   V start=mix(a,b,.22+.19*i)+Y*1.1;
   curve(start-Y,start+Y*2,start+Y*3+Z*1.1,start+Y*4+Z*2.22+X*j,.41,whisker,12);
  }
  for(int k=0;k<19;k++){
   float v=k/19.f;
   V p=muzzle(1,.695-.35*v,j==1?-.64:PI+.64);
   curve(p,p+V(j,-2,1),p+V(j*2,-3,4),p+V(j*(1+.4*cos(k)),-2+sin(k*3+t),8+2*cos(k)),.17,k%4?ivory:whisker,12);
  }
  for(int k=0;k<7;k++){
   V p(j*(.85+.41*k),1.76,-5.76+.41*k);
   curve(p,p+V(j*.45,1,-2),p+V(j*2.1,2,1),p+V(j*2.86,2,2.4),.46,whisker,12);
  }
  V mouth=muzzle(0,.79,j==1?-.236:PI+.236);
  curve(mouth,mouth+V(11*j,-5,-7),{21*j,4*cos(t),1},{13*j,6*sin(t),22},.14,whisker,38);
 }
 F=prev;
}
void crane(V p,float h,float phase,V d){
 d=d.unit();V a=Y.cross(d).unit();
 Frame backup=place(p,a*h,d.cross(a)*h,d*h);
 M feather(0xf5ecd8),tip(0x251e1b);
 oval(V(0),{.135,.153,.52},feather,12);
 curve(-Z*.31,{0,.22,-.61},{0,.06,-.84},{0,.12,-1.03},.058,feather,7,.67);
 oval({0,.127,-1.05},{.071,.085,.14},tip,12);oval({0,.184,-1.09},V(.059),vermilion,10);
 pipe({0,.12,-1.11},{0,.086,-1.46},.041,bronze,6,.002);
 for(int j:{-1,1}){
  pipe({j*.053,-.047,.36},{j*.074,-.18,1.16},.018,tip,4);
  auto node=[&](float u,float w){
   float beta=.73*sin(phase-.76*u);
   return V(j*(u*1.42*cos(beta)),1.46*u*sin(beta)+.19*sin(u*PI),
      -.23+.12*u+.67*powf(u,4)+w*(.63-.28*u));
  };
  for(int i=0;i<17;i++){
   float u=i/17.f,v=u+.061;
   quad(node(u,0),node(v,0),node(v,.94),node(u,.94),i>10?tip:feather);
   tri(node(u,.73),node(v,.73),node(v+.024,1.29),i>8?tip:feather);
  }
 }
 F=backup;
}
V craneAt(float t,int i){
  int flock=i/17;float s=t-(1.55+flock*3.98),j=i%17-8;
  float sign=flock%2?-1:1;
  V a=journey(1.55+flock*3.98);
  return a+V(sign*(s*14+j*2.9),9.2+(flock==2?4.2:0)+3*sin(i*3.71)+1.25*cos(s*.62),-14+abs(j)*2.41-6*s);
}
void beasts(float t){
 riverDragon(t);
 for(int i=0;i<102;i++){
  float sign=i/17%2?-1:1,j=i%17-8;
  V p=craneAt(t,i);
  crane(p,.46+.39*hash2(i,1),5*t+.61*j,V(-sign*14,0,6));
 }
 // Distant shoals follow separate thermal currents.
 for(int i=0;i<172;i++){
  float a=i*.74+t*.15,r=16+18*hash2(i,2);
  V p(i%2?95:-108,62+92*hash2(i,7),-310-248*hash2(i,9));
  crane(p+disk(a)*r,1.6,t*2.17+i,disk(a-PI*.5));
 }
}
