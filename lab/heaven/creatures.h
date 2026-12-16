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
 // Jaw, nose bridge, cheek plates, paired branched horns and long mobile barbels.
 oval({0,.4,-1.4},{4.23,3.91,5.52},jadeM,32);
 oval({0,-1.26,-5.7},{3.22,1.96,5.13},ivory,32);
 oval({0,-2.82,-6.11},{2.91,1.19,4.55},ivory,32);
 oval({0,-2.12,-7.3},{3.07,.24,3.56},ebony,30);
 oval({0,-.5,-9.98},{3.22,1.31,1.47},jadeM,32);
 for(int j:{-1,1}){
  oval({j*1.79,.15,-11.02},{.67,.4,.4},ebony,18);
  oval({j*3.33,.61,-4.05},{1.06,.86,1.38},bronze,24);
  oval({j*3.76,.58,-4.45},{.66,.43,1.12},glow({2.5,1.2,.19}),22);
  oval({j*4.39,.61,-4.63},{.13,.48,.29},ebony,16);
  for(int i=0;i<8;i++){
   float y=1.5+.23*i;
   V p(2.4*j,y,-6);
   curve(p,p+V(3*j,1,-1),{j*5.4,y+1,0},{j*(5.7+i*.53),y+3,5+i*.52},.53,whisker,13);
   V a(3.63*j,1-i*.54,-2.2);
   curve(a,a+V(2*j,0,1),a+V(5*j,-3,5),a+V(4*j,-2*sin(i+t),11+.61*i),.71,i%2?ivory:whisker,13);
   pipe({j*2.69,-1.74,-5-i*.6},{j*2.58,-2.73,-5.27-i*.6},.25,ivory,9,.01);
  }
  V a(1.82*j,2.77,-1),b(4.68*j,8.96,10);
  curve(a,a+Y*4,b-Y*2,b+Y*3,.84,whisker,21);
  for(int i=0;i<4;i++){
   V start=mix(a,b,.22+.19*i)+Y*1.1;
   curve(start-Y,start+Y*2,start+Y*3+Z*1.1,start+Y*4+Z*2.22+X*j,.41,whisker,12);
  }
  for(int k=0;k<19;k++){
   float v=k/19.f;
   V p(j*(1.67+1.12*sin(PI*v)),-3.4,-8.73+v*4.8);
   curve(p,p+V(j,-2,1),p+V(j*2,-3,4),p+V(j*(1+.4*cos(k)),-2+sin(k*3+t),8+2*cos(k)),.17,k%4?ivory:whisker,12);
  }
  for(int k=0;k<7;k++){
   V p(j*(.85+.41*k),1.76,-5.76+.41*k);
   curve(p,p+V(j*.45,1,-2),p+V(j*2.1,2,1),p+V(j*2.86,2,2.4),.46,whisker,12);
  }
  V mouth(j*2.6,-.46,-10);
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
