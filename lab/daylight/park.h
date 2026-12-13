void boulder(V p,V s,M m){
 auto point=[&](int i,int j){
 float t=i*TAU/40,b=j*PI/20-PI/2;
 V u=disk(t)*cosf(b)+Y*sinf(b);V v=u+p;
 float f=.88f+.29f*fb(v.x*1.84f+v.y,v.z*1.84f+v.y,4);
 return p+u*s*min(f,.812f/max(.05f,max(abs(u.x+.21f*u.y),abs(u.y-.16f*u.z))));};
 for(int j=0;j<20;j++)for(int i=0;i<40;i++)
 quad(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),m);
}
void landmark(V p,float h){
 for(int i=0;i<37;i++){
 float t=i/37.f,y=h*t,dy=h/37;
 float r=14-4*t+2*sin(5*t);
 for(int j=0;j<52;j++){
 V v=disk(j*TAU/52),u=disk((j+1)*TAU/52);
 V a=p+v*r+Y*y,b=p+u*r+Y*y;
 quad(a,b,b+Y*dy,a+Y*dy,M(0x466580,FARGLASS).scale(R(.61,.91)));
 beam(a,b,.28,.33,stone);
 pipe(a,a+Y*dy,j%3?.086:.18,chrome,5);
 if(i==36&&j%4==0)pipe(a,a+Y*5,.13,chrome);
 }}
 pipe(p+Y*h,p+Y*(h+7),7,chrome,36,5);
 pipe(p+Y*h,p+Y*(h+23),.53,chrome,12,.14);
}
// Shoreline and inclined arch, all distances in metres.
void crossing(){
 M ivory(0xf4eddd);
 for(int side:{-1,1}){
 V prev,edge;
 for(int i=0;i<=120;i++){
 float a=(i-60)/60.f,b=1-a*a,x=a*54;
 V p(x,2.9f+b*1.68f,side*2.4f),h(x,p.y+b*17,side*(2.68f+b*2.71f));
 if(i){
 beam(prev,h,.65,1.12,ivory);
 beam(p,edge,.32,.64,stone);
 beam(p+Y*.95,edge+Y*.95,.078,.078,chrome);
 for(float dy:{.23f,.4f,.57f,.74f})beam(p+Y*dy,edge+Y*dy,.034,.034,iron);
 if(side==1)box3((edge+p)*.5-Z*2.4-Y*.21,p-edge,Y*.65,Z*4.8,0x686763);
 }
 if(i%3==0&&i>0&&i<120)pipe(p,h,.075,ivory);
 pipe(p,p+Y*.95,.038,iron);
 if(i==3||i==117)box({x,1,0},{2.5,4,6},stone);
 prev=h;edge=p;}}
}
void willow(V p){
 V prev=p;
 for(int i=1;i<=7;i++){
 V b=p+V(sin(i*.82)*.2+i*.29,i*.61,.22*sin(i));
 pipe(prev,b,.47f-.034f*i,bark,12,.44f-.034f*i);prev=b;}
 for(int i=0;i<19;i++){
 float a=i*2.4;
 V base=prev-Y*R(.1,1.78),k=base+Y*R(.55,1.8)+disk(a)*R(.71,1.92);
 pipe(base,k,.14,bark,7,.08);
 for(int j=0;j<5;j++){
 V tip=k+disk(a+R(-.71,.71))*R(1.35,3.27)+Y*R(-.15,1.13);
 pipe(k,tip,.071,bark,6,.016);
 for(int l=0;l<12;l++){
 V start=mix(k,tip,R(.41,1)),end=start+ball()*.72f;
 pipe(start,end,.014,bark,4,.006);
 float length=R(.55,min(4.3f,end.y-.34f));
 M m(R()<.6?0x779530:0x427734,LEAF);
 V r=end;
 for(int t=1;t<=26;t++){
 V v=end-Y*(length*t/26)+X*(.11*sin(t*.18+l)+t*.018)+Z*(.12*sin(a+t*.29));
 pipe(r,v,.0036f,bark,3,.002,false);
 for(int s:{-1,1}){
 V u=V(.065*s,-.136,R(-.087,.087))*R(.62,1.47),o=ortho(u)*R(.009,.019);
 V base=mix(v,r,hash2(l+t,s+j)*.76f);
 u=u+V(hash2(j+t,l+s)-.46f,.21f-hash2(j+l,t),hash2(s+l,t)-.5f)*.093f;
 V mid=base+u*.43f+X*.011f;
 quad(base,mid+o,base+u,mid-o,m.scale(R(.52,1.12)));}
 r=v;}
 }
 }
 }
}
float bank(float x){return 3.25f+sin(x*1.15f)*.47f-.58f*x-.113f*x*x;}
void park(){
 eye={0,1.74,6.15};target={0,2.49,-34};sun=V(.81,.79,-.38).unit();fov=81;shift=.028;exposure=.73;
 panel({},X*960,Z*900,M(0x06897e,WATER));
 skyline({18,0,-338},19,29);skyline({48,0,-455},22,26);
 landmark({69,0,-297},114);highrise({-79,0,-310},22,81,0);
 seed=7234;for(int i=0;i<170;i++){
 float x=i*3-255;
 V p(x,0,-156+R(-16,14));
 box(p,{9,1.8,6},M(0x39422c));for(int k=0;k<22;k++){V u=p+V(R(-4,4),R(1,6),R(-2,3));spray(u,2.6,0x416328,80,true);}
 for(int j=0;j<9;j++)spray(p+V(R(-5,5),R(3,9),0),2.1f,0x689334,40,true);}
 Frame o=place({6,0,-91},V(.98,0,.2),Y,V(-.2,0,.98));crossing();F=o;
 for(int s:{-1,1}){
 oval({s*125.f,.3,-91+s*10.f},{73,2,31},M(0x63823e),28,.02);
 for(int i=0;i<27;i++){
 V a(s*R(56,130),1,-91+s*10+R(-13,8));tree(a,R(5,12),i%2?0x67953c:0x497b30,false);}
 }
 seed=84;for(int i=0;i<200;i++){
 float x=i*.12-14,z=bank(x);
 V a(x,.17,z),b(x+.12,.17,bank(x+.12));
 quad(a,b,b+Z*17+Y*2,a+Z*17+Y*2,M(0x6a812e,ROCK));
 if(i%4==0){
 V k=a+V(R(-.16,.16),-.1,R(-.22,.17));
 float r=R(.35,.72);boulder(k,V(1.3,.81,1)*r,M(R()<.51?0x878579:0x716b5c,ROCK));}
 for(int j=0;j<23;j++){
 V k=a+V(R(-.09,.09),0,R(-.84,.04));k.y=R(-.034,.023);
 oval(k,V(1,.65,.86)*R(.022,.142),M(0x978e7c,ROCK).scale(R(.46,1)),8,.26);}
 for(int j=0;j<16;j++){
 float y=R(.056,1.85);V k=a+V(R(-.08,.08),y*.116,y);
 tuft(k,R(.09,.42)*(x<-2?1.4f:1),j%2?0x607e32:0x79a432,(i+j)%13==0);}
 }
 for(int i=0;i<26;i++){
 float x=R(-17,-6);tree({x,.4,bank(x)+R(5,8)},R(4,10),0x79a332,false);}
 willow({-8.28,.07,-4.63});
 for(int i=0;i<7;i++){
 V p(R(-8,7),0,R(-6,1));
 for(int j=0;j<17;j++){
 V a=p+disk(R(0,TAU))*R(.1,1.54)+Y*R(.006,.035);
 float r=R(.06,.185);
 // Thin, notched water-lily leaves, with sector veins and curled margins.
 float angle=hash2(i,j)*TAU;
 a.y=.0016f+hash2(j,i)*.0021f;
 auto edge=[&](int t,float f){
 float rad=angle+t*.143f;
 float w=.9f+.084f*cosf(rad*3+angle)+hash2(t,j)*.039f;
 float y=(.0048f*sinf(3*rad)+.0036f*hash2(t,j)+.002f)*f*f;
 return a+disk(rad)*V(1,1,.884)*r*w*f+Y*y;};
 M m=M(j%3?0x578337:0x687d39,LEAF).scale(.4f+hash2(i+6,j)*.58f);
 for(int t=0;t<42;t++){
 V b=edge(t,1),c=edge(t+1,1);
 tri(a,b,c,m.scale(.9f+.18f*hash2(t,i)));
 if(t%3==0)tri(a+Y*.0009f,b+Y*.0009f,edge(t+1,.21f)+Y*.0009f,m.scale(1.5));
 }
 if(j==4||j==11){
 V root=a+disk(angle)*r*.63f+Y*.014f;
 for(int t=0;t<21;t++){
 float h=t/21.f;
 V d=disk(t*2.4f),v=d.cross(Y)*.013f;
 V b=root+d*(.033f-.014f*h)+Y*.011f;
 V end=root+d*(.064f-.041f*h)+Y*(.025f+.046f*h);
 M petal(t<11?0xe6a8a4:0xffeadc,LEAF);
 quad(root,b-v,end,b+v,petal);}
 unsigned save=seed;
 oval(root+Y*.036f,.016,0xe9ad2e,10);
 seed=save;}
 }}
 for(int j=0;j<3100;j++){float x=R(2,13),q=R(1.68,7);tuft({x,.17f+q*.116f,bank(x)+q},R(.12,.4),0x719336);}
 for(int i=0;i<77;i++){
 V a(R(3.16,5.8),0,R(-.85,2.21));tuft(a,R(.56,.99),0x68812a);
 if(i%3==0){V t=a+Y*R(.83,1.39)+X*R(-.42,.22);pipe(a,t,.006,0x939447,4);V end=t+(t-a).unit()*(.14+.091*hash2(i,41));pipe(t,end,.017,0x673c1d,8,.013);pipe(end,end+(t-a)*.053,.002,0xc3af7a,4);}}
 for(int i=0;i<34;i++){
 V a(-8.65f+R(-1.8,1.53),.01,-4.62f+R(-1.4,1.36));
 boulder(a,{.59,.396,.61},M(0x5f5b47,ROCK));
 for(int j=0;j<5;j++)tuft(a+disk(j)*.41f,R(.34,.72),0x73a338);}
 for(int i=0;i<120;i++){
 V a(R(-150,150),.46,-128+R(-7,7));
 for(int j=0;j<580;j++){
 V b=a+ball()*R(.6,3.1f);
 V u=ball()*.55,v=ortho(u)*.62;
 quad(b-u,b+v,b+u,b-v,M(0x4f7d31,LEAF).scale(R(.41,1.14)));}
 }
}
