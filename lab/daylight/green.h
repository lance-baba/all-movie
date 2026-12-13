const M bark(0x5d5143,BARK);
void spray(V p,float r,int hue,int count,bool large=false){
 for(int i=0;i<count;i++){
 V u=ball(),a=p+u*r*R(.19,1),d=ball(),v=ortho(d);
 float w=R(.085,.186)*(large?1.6f:1.f);
 V b=a+d*w,t=v*w*.36f;
 M leaf=M(hue,LEAF).scale(R(.35,1.32)*(.8+.32*u.y));
 V h=a+d*w*.31f,j=a+d*w*.74f+Y*.015f; t=t*.68f;tri(a,h+t,h-t,leaf);quad(h+t,j+t*.89f,j-t*.89f,h-t,leaf);tri(j-t*.89f,j+t*.89f,b+Y*.024f,leaf);
 }
}
void branch(V p,V d,float r,int depth,int hue,int quality){
 V e=p+d;
 pipe(p,e,r,bark,depth>1?7:4,r*.68,false);
 if(depth==0){
 spray(e,.36f*quality+.24,hue,quality==2?32:52,quality==2);
 return;}
 float a=R(0,TAU);
 int n=depth==1?4:3;
 for(int i=0;i<n;i++){
 a+=R(1.56,2.5);
 V dir=(d.unit()*.77f+disk(a)*R(.45,1.23)+Y*R(-.42,.39)).unit();
 branch(e,dir*d.len()*R(.6,.91),r*R(.42,.67),depth-1,hue,quality);}
}
void tree(V p,float h,int hue=0x659035,bool near=true){
 Frame old=place(p,X*(h/8),Y*(h/8),Z*(h/8));
 V a;float t=R(0,TAU);
 for(int i=0;i<4;i++){
 V b=a+Y*.59f+disk(t+i)*.092f;pipe(a,b,.236f-i*.024,bark,11,.214f-i*.024);a=b;}
 for(int j=0;j<7;j++){
 V d=disk(j*2.4f+t)*R(.67,1.5)+Y*(j==6?2.14:R(.55,1.68));
 branch(a+Y*R(-.45,-.04),d,.104f,near?4:3,hue,near?1:2);}
 F=old;
}
void bush(V p,float r,int hue){
 for(int i=0;i<20;i++)spray(p+ball()*r*.69f,r*.62f,hue,23);
}
void tuft(V p,float h,int hue,bool blooms=false){
 for(int i=0;i<17;i++){
 V t=disk(R(0,TAU)),l=t.cross(Y)*(.018*h),b=p+t*R(0,h*.24),v=t*h*R(.19,.66);
 V a=b+v*.27+Y*R(.26*h,.62*h),end=a+v+Y*R(-.17*h,.39*h);
 M m=M(hue,LEAF).scale(R(.5,1.32));
 quad(b-l,b+l,a+l*.7,a-l*.7,m);tri(a-l*.7,a+l*.7,end,m);
 if(blooms&&i%5==0){
 V tip=b+Y*R(.65*h,1.4*h)+v*.7; pipe(b,tip,.002,m,3);
 for(int j=0;j<5;j++){V t=disk(1.257*j)*.035f,l=t.cross(Y)*.54f;quad(tip,tip+t*.61+l,tip+t+Y*.018,tip+t*.61-l,cream);}
 oval(tip+Y*.008,.011f,0xffac18,6);}
 }
}
void pot(V p,float h,int hue=0x729341){
 M m=R()<.6?M(0xc16944,CONCRETE):stone;
 pipe(p,p+Y*h,h*.35,m,18,h*.54);
 pipe(p+Y*h*.83,p+Y*h*1.01,h*.57,m,24);
 pipe(p+Y*h,p+Y*h*1.02,h*.51,0x352b24,22);
 for(int i=0;i<6;i++)tuft(p+Y*h+disk(i)*h*.22,h*R(.8,1.6),hue,i%3==0);
}
