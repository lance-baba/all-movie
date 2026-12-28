namespace street {
void parcel(V p,V size,M card,int id,bool near=false){
 Frame save=place(p);
 V h=size*.5;
 if(near)soft({},size,.004,card);else box({},size,card);
 float x=id%2?.07*h.x:0;
 M tape=id%5==1?M(0xe7b778,19):id%5==2?M(0x4b7779,19):M(0xb67c48,19);
 panel({x,h.y+.0005,0},X*.048,Z*size.z,tape);
 for(int s:{-1,1}){
  panel({x,h.y*.62,s*(h.z+.0005)},X*.048,Y*(h.y*.76),tape);
 }
 panel({x,h.y+.001,0},X*.0015,Z*size.z,walnut);
 float w=min(min(h.x*.73f,.113f),h.y*1.85f);
 for(int side:{-1,1}){
  panel({side*(h.x+.0003),h.y-.003,0},Z*size.z,Y*.0018,M(0x926539,19));
  panel({side*(h.x-.002),0,h.z+.0002},X*.001,Y*(size.y-.006),M(0xa17d52,19));
 }
 V q(-h.x*.56,-h.y*.1,h.z+.0012);
 panel(q,X*w,Y*w*.646,paper);
 for(int i=0;i<(near?25:11);i++)
  panel(q+X*(w*(i*.031-.366))+Y*(w*.116)+Z*.00037,X*(w*(i%3?.014:.026)),Y*(w*.2),ink);
 for(int j=0;j<3;j++)panel(q+V(-w*.09,-(.049+.08*j)*w,.00043),X*(w*(j==2?.48:.65)),Y*w*.022,ink);
 if(near||h.x<.09){
  // Non-scannable handling marks. No delivery address.
  for(int j=0;j<6;j++)for(int k=0;k<6;k++)if((j*13+k*k+id+3*j*k)%7<4){
   V m=q+V(w*(.262+.026*j),-w*(.075+.026*k),.00042);
   panel(m,X*w*.027,Y*w*.027,ink);
  }
 }
 if(near){
  V t(.108,-.034,h.z+.001);
  panel(t,X*.062,Y*.046,red);
  for(int s:{-1,1}){
   V p=t+V(s*.011,-.011,.0008);
   panel(p+Y*.009,X*.003,Y*.019,paper);
   tri(p+Y*.026,p+Y*.016-X*.006,p+Y*.016+X*.006,paper);
  }
  panel(t-Y*.013+Z*.001,X*.041,Y*.002,paper);
 }
 F=save;
}
void fruit(V p,int id,float size,bool near=false){
 Frame save=place(p,X*size,Y*size,Z*size);
 int n=near?32:14;
 M peel=M(id==0?0xff8008:id==1?0xc92113:id==2?0xacbf37:0xf4ca37,18).scale(R(.78,1.15));
 auto skin=[&](float a,float b){
  float u=a*TAU,v=(b-.5)*PI;
  float r=cosf(v)*(1+.034*cosf(5*u)*(id==0?.18:1)+(id==2?-.16*sinf(v):.03*sinf(v)));
  return disk(u)*r+Y*(sinf(v)*(id==2?1.18:.993)-(id==1?.19:.08)*powf(b,14)+.07*powf(1-b,12));};
 grid(skin,peel,n,n/2);
 V tip=skin(0,1);
 V end=tip+V(.054,id==0?.04:.225,.04);
 pipe(tip-Y*.05,end,id==0?.123:.047,id==0?0x596822:0x603615,8,.042);
 if(R()<.32||near){
  V d=disk(R(-PI,PI)),w=d.cross(Y),a=end-Y*.03;
  grid([&](float u,float v){return a+d*(u*.814)+w*(v-.5)*(.5*sin(u*PI))+Y*(.135*sin(PI*u)+.076*abs(v-.5)-.128*u);},M(0x366521,LEAF),7,3);
 }
 F=save;
}
void tray(V p,float w,float d,float h,int type,bool near=false,int id=0){
 Frame save=place(p);
 box({0,.009,0},{w,.018,d},birch);
 for(int s:{1,-1})for(int t:{1,-1})box({s*(w*.5-.026),h*.5,t*(d*.5-.026)},{.025,h,.025},oak);
 for(int s:{1,-1})for(int j=0;j<2;j++){
  float y=.018+(j+.5)*(h-.018)*.5;
  box({0,y,s*(d*.5-.006)},{w,(h-.029)*.5,.012},birch.scale(1-.052*j));
  box({s*(w*.5-.006),y,0},{.012,(h-.029)*.5,d-.024},birch);
  for(int t:{1,-1})pipe({t*(w*.5-.026),y,s*d*.5},{t*(w*.5-.026),y,s*(d*.5+.001)},.0026,iron);
 }
 int nx=near?4:6,nz=near?3:4;
 float r=min((w-.033f)/nx,(d-.033f)/nz)*.48f;
 for(int k=0;k<2;k++)for(int i=0;i<nx-k;i++)for(int j=0;j<nz-k;j++){
  // The top layer sits in the gaps between four fruit. Thin the base only in depleted bins.
  float chance=hash2(11*id+i,19+j);
  bool depleted=(id==2||id==7||id==9||id==14);
  if(depleted?(k==1||chance<.31f):(k==1&&chance<.13f+.145f*(id%5)))continue;
  fruit({(i-(nx-k-1)*.5f)*2.06*r,.018+r*(.936+k*1.385),(j-(nz-k-1)*.5f)*2.06*r},type,r,near);
 }
 if(near){
  panel({.066,h*.678,d*.5+.001},X*.074,Y*.039,mint);
  pipe({.066,h*.678,d*.5+.0012},{.066,h*.678,d*.5+.002},.013,gold,24);
 }
 F=save;
}
void cart(float z,float bar){
 Frame back=place({0,0,z});
 for(int s:{-1,1}){
  Samples wheel;
  float x=s*.167;
  pipe({x,.102,0},{x,bar-.012,0},.012,chrome,18);
  pipe({x,.11,0},{x,.68,0},.016,ink,18);
  pipe({x,.679,0},{x,.699,0},.017,red,20);
  pipe({x,bar-.055,0},{x,bar,0},.017,ink,20);
  oval({x,bar,0},.017,ink,18);
  pipe({x,.139,0},{x,.139,.295},.012,iron,18);
  pipe({x,.139,.285},{x,.013,.285},.012,chrome,20);
  pipe({x,.03,.285},{x,0,.285},.016,suv::rubber,20);
  V hub(x,.104183,.023);
  pipe(hub-Z*.023,hub+X*(s*.057),.024,iron,16);
  for(int j=0;j<3;j++){
   float a=j*TAU/3;
   V q=hub+X*(s*.055)+(Y*cosf(a)+Z*sinf(a))*.086;
   V l=q-X*(s*.028);
   pipe(hub+X*(s*.027),l,.024,ink,20,.016);
   pipe(q-X*(s*.019),q+X*(s*.019),.058,suv::rubber,40);
   for(int r:{-1,0,1})ring(q+X*(s*r*.011),Y,Z,.056,.006,suv::rubber,44);
   pipe(q+X*(s*.019),q+X*(s*.022),.041,ink,38);
   ring(q+X*(s*.022),Y,Z,.031,.003,gold,34);
   pipe(q+X*(s*.022),q+X*(s*.026),.012,chrome,28);
  }
  pipe(hub+X*(s*.029),hub+X*(s*.058),.024,gold,22);
  pipe(hub+X*(s*.056),hub+X*(s*.062),.009,chrome,12);
  wheel.report("tyre",s,[](V q){return q.z<.2f?q.y:999.f;});
  wheel.report("stand",s,[](V q){return q.z>.25f?q.y:999.f;});
 }
 pipe({-.167,bar,0},{.167,bar,0},.0156,ink,36);
 for(int i=-21;i<=21;i++)ring({i*.0063,bar,0},Y,Z,.01538,.00075,suv::rubber,24);
 soft({0,.16,.173},{.393,.026,.339},.01,ink);
 // An open canvas carrier on its own frame, with visible lining.
 for(int s:{-1,1}){
  soft({s*.19,.399,.173},{.012,.452,.309},.005,teal);
  soft({0,.399,.173+s*.15},{.38,.452,.012},.005,teal);
  soft({s*.19,.62,.173},{.014,.024,.309},.006,ink);
  soft({0,.62,.173+s*.15},{.39,.024,.016},.006,ink);
  soft({s*.101,.391,.332},{.024,.396,.006},.003,M(0xe5b669,LINEN));
 }
 soft({0,.378,.344},{.305,.204,.034},.016,teal.scale(1.32));
 soft({0,.474,.362},{.286,.009,.008},.003,ink);
 soft({.083,.461,.370},{.013,.032,.006},.003,brass);
 soft({0,.404,.364},{.087,.036,.003},.002,wheat);
 pipe({0,.404,.366},{0,.404,.367},.011,mint,22);
 F=back;
}
}
