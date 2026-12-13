const M dark(0x22352f),red(0xc64422),tile(0xe8d8bd,CONCRETE);
void chair(V p,float angle){
 V d=disk(angle);Frame f=place(p,d,Y,d.cross(Y));
 for(float x:{-.19f,.19f}){
 pipe({x,0,.22},{x,.53,-.16},.017,iron);
 pipe({x,0,-.2},{x,.46,.17},.017,iron);
 pipe({x,.46,-.17},{x,.88,-.28},.018,iron);}
 for(int i=0;i<5;i++)box({0,.46f,i*.084f-.18f},{.43,.029,.076},oak);
 box({0,.794,-.24},{.447,.133,.043},oak);
 F=f;
}
void cafe(V p){
 pipe(p,p+Y*.7,.046,iron);
 pipe(p,p+Y*.04,.23,iron,16);
 pipe(p+Y*.695,p+Y*.762,.383,oak,32);
 pipe(p+Y*.76,p+Y*.86,.044,cream,14);
 ring(p+Y*.82+X*.056,X,Y,.03,.009,cream,12);
 chair(p-X*.516,-1.35);chair(p+X*.53,1.28);
}
void bike(V p){
 Frame old=place(p,X,V(0,.992,-.125),Z);
 V a(-.54,.34,0),b(.55,.34,0),c(-.09,.289,0),e(-.22,.83,0),h(.426,.81,0);
 M paint(0x047488,METAL);
 for(V q:{a,b}){
 ring(q,X,Y,.321,.023,0x151515,48);ring(q,X,Y,.3,.012,chrome,48);
 for(int j=0;j<30;j++)pipe(q,q+(X*cos(j*TAU/30)+Y*sin(j*TAU/30))*.3,.0018,chrome,3);}
 for(auto t:vector<pair<V,V>>{{a,c},{a,e},{c,e},{c,h},{h,e},{b,h}})pipe(t.first,t.second,.019,paint);
 ring(c+Z*.032,X,Y,.09,.012,iron);pipe(c+Z*.036,c+Y*.145+Z*.036,.012,chrome);
 box(c+Y*.145+Z*.11,{.04,.027,.12},iron);
 pipe(e,e+Y*.11,.016,chrome);oval(e+Y*.11,{.14,.042,.081},0x532f17);
 pipe(h,h+Y*.24-X*.044,.019,chrome);
 pipe(h+Y*.24-X*.044-Z*.26,h+Y*.24-X*.044+Z*.26,.018,iron);
 for(int i=0;i<7;i++)box({.654,.73f+i*.032f,0},{.3,.023,.32},oak);
 F=old;
}
void awning(float from,float w){
 M rust(0xc84421);
 int stripes=int(w/.307);
 for(int i=0;i<stripes;i++){
 float s=w/stripes,x=from+(i+.5f)*s;M m=i%2?cream:rust;
 panel({x,2.965,.667},X*s,V(0,-.746,1.32),m);
 box({x,2.49,1.32},{s,.226,.027},m);}
 for(float x:{from+.029f,from+w-.029f}){
 pipe({x,2.15,.03},{x,2.58,1.32},.024,iron);
 pipe({x,3.34,.03},{x,2.58,1.32},.024,iron);}
}
void shopfront(int count,bool front){
 float w=1.19,L=count*w;
 box({L/2,1.72,-3.31},{L,3.4,.14},0x604932);
 for(int j=0;j<count;j++){
 float x=(j+.5)*w;
 box({x,.29,.005},{w,.59,.14},dark);
 if(front&&j==2){
 box({x,.43,.1},{1.18,.86,.12},oak);
 box({x-.38f,1.09,.21},{.033,.52,.051},brass);
 box({x,1.54,.053},{.761,.34,.031},brass);
 box({x,1.54,.071},{.741,.318,.012},dark);
 for(float u:{-.28f,.28f})pipe({x+u,1.70,.055},{x,1.94,.041},.005,brass);
 label(5,{x,1.59,.081},.42,.103);label(15,{x,1.44,.081},.57,.047);
 }else{
 box({x,.61,.09},{w,.071,.245},oak);
 box({x,1.92,.06},{w,.045,.07},dark);}
 panel({x,1.61,0},X*w,Y*2.71,glass.scale(.41));
 box({j*w,1.56,0},{.081,3.12,.18},dark);
 box({x,2.42,.02},{w,.083,.13},dark);
 for(int k=0;k<5;k++){
 float y=.75+.37*k;
 box({x,y,-2.29},{w,.044,.4},oak);
 for(int t=0;t<6;t++){
 float h=R(.11,.27);
 pipe({x-.5f+.18f*t,y,-2.18},{x-.5f+.18f*t,y+h,-2.18},.063,R()<.43?cream:0xb96025);}
 }
 if(j%2==1){
 pipe({x,2.16,-1.02},{x,3.21,-1.02},.009,iron);
 pipe({x,2.08,-1.02},{x,2.24,-1.02},.183,brass,20,.05);
 oval({x,2.07,-1.02},.083,M(V(6,3,1),LIGHT));}
 }
 box({L*.5f,3.46,0},{L,.79,.29},dark);
 awning(.13,L-.26);
 box({L*.5f,3.94,.06},{L,.17,.57},tile);
 box({L*.5f,3.84,.36},{L,.037,.052},brass);
 if(front){
 label(2,{L*.327f,3.58,.154},2.56,.376);
 label(3,{L*.751f,3.54,.154},2.64,.189);
 }else label(4,{L*.56f,3.56,.155},4.76,.267);
 for(int j=0;j<3;j++){
 float y=4+j*3.5;
 box({L*.5f,y+1.75f,-.24},{L,3.5,.35},tile);
 for(int t=0;t<20;t++)panel({L*.5f,y+t*.175f,-.062},X*L,Y*.009,M(0xbbae93));
 for(int i=0;i<count/2;i++){
 float x=i*2*w+w;
 box({x,y+1.77f,-.061},{1.56,2.23,.011},M(0x506572,MIRROR));
 for(int k=-1;k<=1;k++)box({x+k*.77f,y+1.77f,.02},{.075,2.3,.19},dark);
 for(float h:{.69f,2.39f,2.88f})box({x,y+h,.027},{1.62,.071,.196},dark);
 box({x,y+.62f,.07},{1.85,.14,.36},stone);
 if(i%3==0||j==1){
 box({x,y+.8f,.31},{1.63,.29,.26},oak);
 for(int k=0;k<27;k++)spray({x+R(-.76,.76),y+1.02f,.34},.194,0x6e911d,14);
 }
 }
 box({L*.5f,y+3.46f,.03},{L,.12,.43},stone);
 }
 for(float x:{.14f,L-.14f}){
 box({x,2,.05},{.38,4,.32},tile);
 pipe({x,0,.227},{x,13,.227},.064,iron);
 for(int i=0;i<10;i++)pipe({x,.4f+1.33f*i,.227},{x,.45f+1.33f*i,.227},.082,chrome);}
}
void drain(float x){
 box({x,.004,2.92},{.83,.012,.395},M(0x777472,METAL));
 box({x,.011,2.92},{.77,.006,.34},0x11100e);
 for(int t=-7;t<=7;t++)box({x+t*.051f,.017,2.92},{.024,.011,.345},M(0x8a827b,METAL));
}
void paving(){
 panel({},X*600,Z*600,M(0x565456,ASPHALT));
 box({18,.03,-27.5},{41.4,.116,60.4},0x585650);
 for(int i=-4;i<30;i++)for(int j=-32;j<5;j++){
 float x=i*.6f,z=j*.6;
 box({x,.098,z},{.594,.042,.594},M(0xb1a799,CONCRETE).scale(R(.71,1.15)));
 if(i==-3||j==3){
 Frame tmp=place({x,0,z},i==-3?Z:X,Y,i==-3?-X:Z); box({0,.121,0},{.58,.013,.31},M(0xdca64a,CONCRETE));
 for(int k=0;k<4;k++)box({0,.13,(k-1.5f)*.07f},{.51,.012,.032},M(0xeab849,CONCRETE));F=tmp;}
 }
 for(int i=-2;i<41;i++){
 box({float(i),.077,2.676},{.99,.16,.19},stone.scale(R(.56,.83)));
 box({-2.71,.077,-float(i)},{.19,.16,.99},stone.scale(R(.56,.83)));}
 for(int j=0;j<8;j++)panel({-3.52f-j*.92f,.003,1.04},X*.46,Y.cross(X)*2.91,M(0xfaf2df,PAINT));
 for(int j=0;j<9;j++)panel({-.02,.003,3.45f+j*.87f},X*2.68,Z*.447,M(0xfaf2df,PAINT));
 for(int i=-1;i<23;i++)panel({-6.68f,.002,-6-i*4.f},X*.123,Z*2.14,M(0xf2b737,PAINT));
 panel({-3.09,.004,-21},X*.108,Z*39,M(0xf7b430,PAINT));
 for(int i=0;i<6;i++)drain(-1.93+i*4.5f);
 for(int i=0;i<540;i++){
 float x=R(-2.71,11),z=2.8+powf(R(),4)*2.77;
 V p(x,.007,z),d=disk(R(0,TAU))*.066,l=d.cross(Y)*.37;
 quad(p,p+d*.6+l,p+d+Y*.012,p+d*.6-l,M(R()<.4?0xaf692b:0xc19b43));}
}
void lane(){
 eye={-5.73,1.27,8.53};target={.32,1.96,-.56};fov=76;shift=.085;sun=V(-.88,.62,.61).unit();exposure=.74;
 paving();
 skyline({0,0,-143},12,24);
 for(int i=0;i<8;i++){
 float z=-13-i*12;
 box({-16.5f,1,z},{12,2,12},tile);
 highrise({-18.3,0,z},12,R(9,25),i%4);
 if(i>0)highrise({6,0,z},12,R(12,20),3);
 tree({-10.74,0,z+3},R(7,12),0x6e922e,i<4);
 tree({-1.65,.1,z+.5f},R(7,10),0x729136,i<3);}
 Frame old=place(Y*.12);
 shopfront(8,true);
 Frame side=place({0,0,-11.9},Z,Y,-X);shopfront(10,false);F=side;
 for(int i=0;i<4;i++)pot({.14f+i*.42f,0,.42},R(.31,.57));
 for(int i=0;i<14;i++)pot({-.49,0,-1.f*i*.61f},R(.34,.61));
 cafe({4.93,0,.97});cafe({7.3,0,1.0});
 for(int i=0;i<3;i++)cafe({-1.18,0,-2.5f-i*2.19f});
 bike({.44,0,1.46});
 box({3.85,.58,1.23},{.69,1.01,.08},oak);
 box({3.85,.58,1.284},{.61,.93,.042},dark);
 label(12,{3.85,.864,1.31},.42,.099);
 for(int j=0;j<7;j++)panel({3.79,.706f-j*.071f,1.314},X*R(.19,.39),Y*.013,cream);
 for(float x:{3.56f,4.14f})for(float z:{.85f,1.38f})beam({x,0,z},{x,1.11,1.22},.045,.05,oak);
 pipe({-.11,3.96,.36},{-1.41,3.96,.36},.042,iron);
 pipe({-1.03,3.95,.36},{-1.03,3.48,.36},.025,iron);
 V board(-1.03,3.21,.36);
 pipe(board-Z*.078,board+Z*.08,.51,brass,60);
 pipe(board+Z*.08,board+Z*.093,.478,dark,60);
 ring(board+Z*.102,X,Y,.441,.009,cream,48);
 label(9,board+Z*.107+Y*.063,.619,.238);label(10,board+Z*.107-Y*.161,.49,.064);
 F=old;
 tree({9.21,.1,2.08},9.6,0x7d9542);
 tree({-11.26,0,4.29},9.15,0x6f943e);
 seed=7634;
 for(int i=0;i<7;i++){
 highrise({17.f+14*i,0,-7},13,R(11,28),3);
 tree({13.f+7*i,.1,1.65},R(6,9),0x75803e,false);
 }
 highrise({4,0,-18.1},12,15,0);
 highrise({-12,0,32},14,22,2);
 highrise({18,0,40},22,68,2);
 tree({-1.72,.1,-8.36},8.39,0x6c9337);
 V pole(-2.29,.08,-3.95);
 pipe(pole,pole+Y*4.16,.053,iron,12);
 pipe(pole,pole+Y*.38,.108,iron,14,.073);
 V sign=pole+Y*3.54+Z*.096;
 box(sign,{1.71,.476,.057},cream);
 box(sign+Z*.032,{1.669,.427,.04},0x09609c);
 label(8,sign+Z*.056,1.499,.198);
 pipe(pole+Y*2.48,pole+Y*2.48+Z*.173,.362,red,42);
 pipe(pole+Y*2.48+Z*.172,pole+Y*2.48+Z*.18,.288,cream,42);
 label(7,pole+Y*2.48+Z*.184,.4,.28,0x171a18);
 for(int j=0;j<7;j++){
 V a(-3.16,0,-8-j*13.f);
 pipe(a,a+Y*7,.121,0x847c6a,16,.087);
 for(int h=0;h<2;h++)box(a+Y*(6.25f+.49f*h),{1.31,.1,.09},iron);
 for(int i=0;i<4;i++){
 V b=a+Y*(6.95f-.41f*(i%2))+X*(i*.375f-.5f);
 pipe(b-Y*.33,b,.067,stone);
 if(j<6)for(int k=0;k<22;k++){
 auto arc=[&](float t){return b-Z*13*t-Y*(t*(1-t)*(2.3f+i*.33f));};
 pipe(arc(k/22.f),arc((k+1)/22.f),.018,iron,5);}
 }
 }
 for(int i=0;i<14;i++){
 V a(-2.49,.12,-4.f-i*2);
 pipe(a,a+Y*.72,.073,iron,12);
 pipe(a+Y*.54,a+Y*.63,.074,brass,12);}
 // Recessed shutters, pilasters and back lane below the distant offices.
 for(int i=0;i<20;i++){
 V a(10.39f+i*2.25f,1.75,-.09);
 box(a,{2.28,3.5,.41},0x483f36);
 for(int j=0;j<31;j++)box(a+V(0,j*.098f-1.52,.24),{2.14,.087,.098},M(i%3==1?0x61716f:0x7f7869,METAL));
 box(a+V(1.11,0,.35),{.28,3.51,.74},tile);
 box(a+V(0,1.63,.6),{2.25,.25,1.98},dark);
 }
 for(int i=0;i<17;i++){
 V a(-.27,1.75,-13.1-i*2.17);
 box(a,{.61,3.51,2.19},0x454037);
 box(a+V(-.33,0,.93),{.56,3.52,.31},tile);
 box(a+V(-.62,1.66,0),{2.11,.21,2.19},tile);
 for(int j=0;j<24;j++)box(a+V(-.31,j*.126f-1.54,0),{.15,.11,2.16},M(0x606057,METAL));}
 pipe({.21,.48,1.43},{.041,.125,1.68},.013,iron);
 for(int i=0;i<30;i++){
 V a(R(8.6,10),.15,2.1f+R(-.37,.29));tuft(a,R(.17,.45),0x859530);
 }
}
