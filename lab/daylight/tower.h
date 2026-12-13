void highrise(V p,float w,float h,int style){
 Frame old=place(p);int floors=max(2,int(h/3.55f));
 float dy=h/floors;
 M frame=style==0?stone:style==1?chrome:style==2?M(0x65727a,METAL):M(0xc9b991);
 box(Y*h*.5,{w-.2f,h,w-.2f},0x23415a);
 for(int side=0;side<4;side++){
 V n=disk(PI*.5*side);Frame back=place(n*w*.5,Y.cross(n),Y,n);
 int nx=int(w/1.82f);
 for(int i=0;i<floors;i++){
 float y=i*dy;
 for(int j=0;j<nx;j++){
 M pane((style%2?0x60849a:0x506879),FARGLASS);
 panel({w*((j+.5f)/nx-.5f),y+dy*.5f,0},X*w/nx,Y*dy,pane.scale(R(.46,.97)));
 if(style==3&&j%2&&i%3)box({w*((j+.5f)/nx-.5f),y+.4f,.32f},{w/nx,.66,.66},frame);}
 box({0,y,.06},{w,.16f+style*.117f,.25},frame);
 }
 for(int j=0;j<=nx;j++){float x=w*(float(j)/nx-.5f);
 box({x,h*.5f,.16},{j%4?.094f:.34f,h,j%4?.14f:.53f},frame);}
 box({0,h,.1},{w,.65,.32},frame);
 F=back;}
 box({0,h+.65f,0},{w*.64f,1.68f,w*.54f},frame);
 for(int i=0;i<5;i++){V a(R(-.3,.3)*w,h,R(-.23,.23)*w);box(a+Y*1.65f,{2,2.6,2},chrome);
 pipe(a,a+Y*R(4,8),.075,iron);}
 F=old;
}
void skyline(V base,int count,float spacing){
 for(int i=0;i<count;i++){
 float h=R(25,94);
 highrise(base+X*(i-count*.5f)*spacing+Z*R(-55,0),R(15,22),h,int(R(0,4)));}
}
void officeBay(float w,int floor,int j){
 float H=4.05f;
 M mull(0x465056,METAL);
 panel(Y*1.97f,X*w,Y*4.02f,glass.scale(R(.74,1.15)));
 box({-w*.5f,2,.033f},{.091,4.1,.19},mull);
 box({-w*.5f,2,.136f},{.055,4.1,.032},chrome);
 box({0,3.29f,0},{w,.074,.19},mull);
 box({0,3.68f,-.138f},{w,.67,.09},0x142a30);
 if(R()<.66f){
 float h=R(.3,2.84);
 box({0,3.24f-h/2,-.21f},{w-.11f,h,.03},M(R()<.72?0xc2bba6:0x879ca1).scale(R(.6,1.15)));
 for(float y=0;y<h;y+=.077f)
 panel({0,3.24f-y,-.184f},X*(w-.12f),Y*.015,0x655f53);
 }
 if(j%4==1)box({0,1.6,-2.3},{.38,3.3,.4},stone);
 if(j%2==0&&j>1){
 box({0,.76,-1.63},{w*1.61f,.08,.87},oak);
 box({.3,1.14,-1.78},{.65,.4,.066},iron);
 box({.3,.94,-1.78},{.067,.39,.044},iron);
 box({-.43,.8,-2.16},{.51,.67,.09},0x212023);}
 if(R()<.68f&&j>0)panel({0,3.2,-2.67},X*w*.82,Z*.17,M(V(4,3.44,2.5),LIGHT));
 if(j%3==0&&floor>0&&j!=0){
 box({0,2,.23},{.104,4.06,.59},brass);
 box({0,2,.53},{.125,4.06,.036},M(0xe0b576,METAL));}
}
void offices(){
 eye={-10,5.2,13.4};target={-2,7,-3.4};fov=82;shift=.158;sun=V(-.84,.82,.52).unit();exposure=.78;
 box({0,-.1,0},{800,.2,800},stone);
 skyline({0,0,-139},14,26);
 highrise({-48,0,-31},21,75,1);highrise({-37,0,24},20,59,2);
 highrise({12,0,68},22,67,0);
 for(int level=0;level<11;level++){
 float y=level*4.05;
 box({14,y,-19},{28,.46,38},stone);
 box({14,y+3.36f,-19},{27,.17,37},0x575154);
 box({14,y+1.8f,-19},{16,3.6,23},0x746051);
 for(int side=0;side<2;side++){
 V u=side?Z:X,n=side?-X:Z;
 int count=side?21:15;Frame back=place(Y*y,u,Y,n);
 float w=1.82;
 for(int j=0;j<count;j++){
 Frame prev=place(X*(w*(j+.5f)*(side?-1:1)));
 officeBay(w,level,j);F=prev;}
 F.o=F.o-Y*y;float mid=w*count*(side?-.5f:.5f),lip=(level==1||level==4||level==7)?2.1f:.38f;
 box({mid,y,lip*.42f},{w*count,.32,lip*1.16f},stone);
 box({mid,y-.18f,lip*.45f},{w*count,.052,lip*1.09f},oak);
 box({mid,y+.206f,lip*.79f},{w*count,.079,lip*.25f},iron);
 if(lip>1){
 box({mid,y+.39f,1.49},{w*count,.5,.89},stone);
 for(int j=0;j<count*3;j++){
 float x=(j+.5)*w/3*(side?-1:1);
 spray({x,y+.7f,1.57},.45,j%4?0x608827:0x8caa36,68);
 if(R()<.46)for(int l=0;l<6;l++)spray({x,y+.7f-l*.131f,2.03f},.14,0x739a41,8);
 }
 for(int j=0;j<count;j++){
 float x=(j+.5)*w*(side?-1:1);panel({x,y+.84f,1},X*(w-.02f),Y*1.38,glass);}
 box({mid,y+1.54f,1},{w*count,.052,.04},chrome);}
 F=back;}
 box({0,y+2,0},{.21,4.06,.21},iron);box({-.19f,y,.19f},{.38,.32,.38},stone);
 if(level==1||level==4||level==7){
 box({-1.05f,y,1.05f},{2.1,.32,2.1},stone);
 box({-1.05f,y-.18f,1.05f},{2.1,.052,2.1},oak);
 box({-1,y+.4f,1},{2,.5,2},stone);bush({-1,y+.82f,1},1.04,0x57892f);}
 }
 seed=753;for(int i=0;i<16;i++)tree({-16,0,3-i*8.f},R(8,14),0x769935,i<4);
 for(int i=0;i<6;i++)tree({-5,0,-6-i*7.f},R(5.6,8),0x74953c,i<3);
 tree({-20,0,10},10,0x85aa37);
 for(int i=-19;i<=-1;i++){
 for(int j=-63;j<=16;j++)box({i+.5f,.008,j+.5f},{.989,.019,.989},stone.scale(R(.57,.95)));}
 for(int i=0;i<9;i++){
 V t(-15.9,.14,3-8*i);
 box(t,{2,.25,6},M(0xa5a6a0,CONCRETE));
 for(int j=0;j<9;j++)bush(t+Z*(j*.62f-2.47f)+Y*.39f,.58,0x618a2e);
 box(t+X*1.41+Y*.28,{.57,.143,3.1},oak);
 for(int s:{1,-1})box(t+X*1.41f+Z*s+Y*.07,{.5,.38,.07},iron);}
 for(int j=0;j<14;j++){
 V a(-22,.04,6-j*5);
 panel(a,X*.128,Z*2.81,M(0xd2b142,PAINT));}
 box({-24,0,-6},{8,.01,181},M(0x47484b,ASPHALT));
 for(int i=0;i<8;i++){
 V a(1.36,4.61f,-7.f-i*3.6f);
 box(a,{.67,.66,1.22},stone);
 for(int l=0;l<12;l++)box(a+V(-.341,-.24f+l*.044f,0),{.025,.018,1.13},iron);}
}
