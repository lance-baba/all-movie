#include "lens.h"
#include "room.h"
void sleeve(V a,V b,M coat){
 V v=(b-a).unit();
 pipe(a,b,.068,coat,36,.043);
 for(int j=0;j<6;j++){
  float r=.046+.0032*j;
  pipe(b-v*(.034*j+.015),b-v*(.034*j),r,coat.scale(.94),36,r*.955);
 }
 pipe(b-v*.07,b+v*.016,.047,coat.scale(.68),32,.039);
 pipe(b+v*.016,b+v*.021,.04,cream,32,.039);
}
void finger(V a,V b,float r){
 pipe(a,b,r,flesh,22,r*.81);oval(a,V(r),flesh,18);oval(b,V(.81*r),flesh,20);
}
void pinch(V a,int j,M col){
 auto old=place(a,X*j,Y,Z);
 sleeve({.34,-.37,.074},{.08,-.096,0},col);
 V elbow(.34,-.37,.074);
 oval(elbow,V(.068),col,28);pipe(elbow,elbow+V(.62,-.65,.17),.068,col,36,.09);
 finger({.072,-.079,0},{.037,-.035,-.008},.031);
 oval({.041,-.029,-.012},{.041,.048,.022},flesh,32);
 for(int i=0;i<4;i++)finger({.048f,-.005f-.016f*i,-.012},{-.016f+.009f*i,-.015f*i,-.012},.010);
 finger({.046,-.037,.01},{.021,-.016,.017},.014);
 finger({.021,-.016,.017},{-.004,-.002,.011},.0128);
 oval({-.004,-.001,.021},{.009,.006,.002},M(0xf3b493),20);
 F=old;
}
void grab(V a,int j,M coat){
 auto old=place(a,X*j,Y,Z);
 sleeve({.83,-.28,.04},{.102,-.036,.0},coat);
 finger({.077,-.026,0},{.031,0,-.012},.036);
 oval({.025,.004,-.017},{.044,.049,.031},flesh,32);
 for(int i=0;i<4;i++){
  float h=.034-i*.021;
  finger({-.017,h,-.018},{-.023,h,.011},.0116);
  finger({-.023,h,.011},{.004,h,.023},.011);
 }
 finger({.052,.006,.015},{.03,.027,.022},.016);
 finger({.03,.027,.022},{.002,.014,.033},.014);
 F=old;
}
void tool(V o,V dir){
 V u=ortho(dir),v=dir.cross(u);
 pipe(o-dir*.065,o+dir*.047,.019,0xd76014,32,.022);
 for(int i=0;i<8;i++){
  V off=(u*cosf(i*.785)+v*sinf(i*.785))*.019;
  pipe(o-dir*.059+off,o+dir*.038+off,.004,iron,12);
 }
 pipe(o+dir*.047,o+dir*.062,.023,iron,32,.016);
 pipe(o+dir*.062,o+dir*.197,.0051,chrome,24);
 pipe(o+dir*.197,o+dir*.21,.0051,dark,12,.0015);
}
void sceneAt(){
 F={};seed=106;room();
 if(T<2.5){
  float e=at(.02,.61)-.41*at(.78,1.2)+.46*at(1.22,1.64)-1.47*at(2,2.6);
  float h=.153*e;
  V a={-.038f,1.966f+h,.39f};
  box(a+Y*.046,{.112,.149,.002},paper);
  pinch(a-X*.045,-1,blue);
  V head(-.22,1.602+h*.44,.68);
  oval(head,{.098,.127,.111},flesh,38);
  oval(head+V(0,.028,.036),{.11,.122,.11},M(0x281c18),40);
  for(int k=0;k<190;k++){
   V v=ball();if(v.z<-.3||v.y<-.7)continue;
   V p=head+V(0,.027,.036)+v*V(.107,.116,.106);
   pipe(p,p+V(-.019,.024,.009),.008,M(0x2f221a),8,.001);
  }
  oval(head-Y*.329,{.224,.222,.15},blue,38);
  pipe(head-Y*.23,head-Y*.097,.069,blue,26);
  cam({.46,1.56,2.14},{-.075f,2.108f+.069f*e,.205},.95-.117*at(0,2.5));
 }else if(T<4){
  float p=at(2.51,3.48);
  V a={0,1.42,.91};
  V u=(X+Y*(.52-.57*p)).unit();
  V v=(Y-u*u.y).unit();
  V tip=a+u*.095;
  V back=tip-u*.2;
  for(int j:{-1,1}){
   V q=back+Z*(j*.082*p)+v*(j*.074*(1-p)+.015*p);
   tri(tip,back,q,paper);tri(tip,back,back-v*.028,M(0xd5b578));
   if(p<.999)tri(q,tip,tip+(q-back)*(1-p),paper);
  }
  pinch(a-u*.034-Y*.022,-1,blue);
  pinch(tip+X*(.25*at(3.2,3.93)),1,blue);
  cam({.13,1.84,1.43},a,.43);
 }else if(T<6){
  float p=sat((T-4.13)/1.35);
  float z=1.54-1.455*p;
  float y=2.478-.59*(1-p)*(1-p);
  V tip(-.263f*(1-p)*(1-p),y,z);
  V dir=V(.53*(1-p),1.18*(1-p),-1.42).unit();
  plane(tip,dir,sin(p*TAU)*.29);
  if(T<4.68)pinch(tip-dir*.174-Y*(.024+at(4.1,4.66)*.42)-X*(at(4.13,4.5)*.26),-1,blue);
  float k=at(4.42,5.72);
  cam(mix(V(1.43,2.39,2.73),V(.57,2.43,1.26),k),mix(tip+V(.025,.0,-.06),V(0,2.405,.23),k),.89-.24*k);
 }else if(T<7.25){
  ladder(-.434);float k=at(6.32,7.21);
  V tip={0,2.478f-.192f*smooth(sat((k-.51f)/.49f)),.085f+.343f*k};
  plane(tip,-Z,0);pinch(tip+Z*.184+X*(.019+.14*(1-at(6,6.32))),1,wine);
  cam({.6,2.08,1.47},{-.066,2.345,.239},.804);
 }else if(T<9.8){
  float p=at(7.22,7.83);
  V a={.03f,1.84f+.02f*sinf(T*5),.816f};
  V u=X*.215,v=Y*(.017+.133*p);
  stamp(1,a,u,v);
  for(int j:{-1,1})pinch(a+X*(j*.106)-v*.28,j,wine);
  cam(a+V(.012,.036,.48),a,.31-.049*at(7.25,9.8));
 }else if(T<11.4){
  // One decisive gesture of official acceptance, viewed over the counter.
  box({0,1.06,.72},{2,.09,.99},teak);
  V o(0,1.106,.77);
  stamp(T>10.3?5:1,o,X*.215,-Z*.15);
  float h=(1-at(9.85,10.23)+at(10.38,10.82))*.254;
  V a=o+V(.05,h+.001,.047);
  box(a+Y*.004,{.104,.008,.038},M(0x8e2322));
  box(a+Y*.014,{.111,.014,.046},teak);
  pipe(a+Y*.017,a+Y*.076,.014,iron,24,.024);
  oval(a+Y*.082,{.032,.023,.026},lacquer,32);
  grab(a+Y*.078,1,wine);
  cam(o+V(.006,.49,.203),o+X*.022,.3-.064*at(10.46,11.36));
 }else if(T<13.36){
  ladder(-.475);
  float reach=at(11.62,12.19),up=at(12.47,13.4);
  V a(-.08+.19*up,1.69+.13*up,.86);
  pipe(a+Y*.04,a+Y*.11,.021,0xde6925,36);tool(a,Y);grab(a-Y*.033-X*(.38*up)-Y*(.24*up),-1,blue);
  grab(a+Y*.056+X*((1-reach)*.348),1,wine);
  cam({.027,1.72,1.58},{-.04,1.752,.855},.364);
 }else if(T<16){
  V a(.791,2.585,.056);
  float f=at(13.38,15.46),turn=f*16;
  V p=a+Z*(.015*(1-f));
  panel(a-Z*.001,X*.46,Y*.47,cream);screw(p,.011,turn);
  V axis=V(.53,.18,-1).unit();
  tool(p+Z*.003-axis*(.21+.52*(1-at(13.35,13.83)+at(15.49,15.99))),axis);
  cam(a+V(-.152,.095,.207),a+Y*.004,.098+.035*at(13.4,16));
 }else{
  sign();ladder(.58-1.99*at(16,18.44));
  float w=at(17.24,19.32);
  cam({.138,2.07,1.97},{.306f*w,2.36,.15},.61+.762*w);
 }
}
int main(int argc,char**argv){
 FILE *fp=fopen("inks","rb");assert(fp&&fread(inks,1,sizeof inks,fp)==sizeof inks);fclose(fp);
 int W=atoi(argv[1]),S=atoi(argv[2]),fps=atoi(argv[3]),N=fps?fps*22:argc-4;
 double begin=omp_get_wtime();
 for(int i=0;i<N;i++){
  T=fps?(i+.5)/fps:atof(argv[4+i]);
  for(auto &s:sets){s.mat.clear();s.tri.clear();}
  sceneAt();commit();raster(W,S);rtcReleaseScene(world);
  fprintf(stderr,"frame %d %.3f sec elapsed %.3f\n",i,T,omp_get_wtime()-begin);
 }
}
