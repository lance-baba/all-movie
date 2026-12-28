#pragma once
namespace yard {
void fork(V p,V d,float r,int level){
 V q=p+d;
 V mid=p+d*.52f+ball()*(.082*d.len());
 int seg=level>1?13:6;
 M skin(0x765943,TRUNK);
 pipe(p,mid,r,skin,seg,r*.84,false);
 pipe(mid,q,r*.842,skin,seg,r*.671,false);
 if(level<2){
  int color=R()<.42?0x69933b:0x8ca943;
  spray(q,.39,color,level?9:17);
  if(!level){spray(mid,.25,color,6);return;}
 }
 float a=R(0,TAU);
 for(int i=0;i<(level==1?4:3);i++){
  a+=R(1.74,2.44);
  V v=(d.unit()*.89+disk(a)*R(.43,1.34)+Y*R(-.56,.51)).unit();
  if(q.y<2.72)v.y=max(.06f,v.y);
  fork(q,v*d.len()*R(.61,.82),r*R(.44,.645),level-1);
 }
}
void oldTree(V at){
 auto f=place(at);
 const M bark(0x7a614a,TRUNK);
 auto axis=[](float h){return V(.048*sin(2.82*h)+.043*h,h,.046*sin(h*3.8));};
 auto trunk=[&](float u,float v){
  float h=2.103*v,t=u*TAU;
  float radius=.271-.039*h+.012*cos(t*6+h*2.3)+.012*sin(t*11+h)+.004*cos(t*34-h*3)
    +.13*exp(-h*5)*(.76+.33*sin(7*t))+.025*exp(-27*(h-1.86)*(h-1.86));
  return axis(h)+disk(t)*radius;
 };
 grid(trunk,bark,160,124);
 for(int i=0;i<9;i++){
  V u=disk(i*2.4);
  form({axis(.649),axis(.258)+u*.197,axis(.099)+u*.293,u*.524+Y*.033,u*R(.59,.79)-Y*.024},
       {.14,.128,.078,.044,.009},bark,Y,.91,15,19,.002);
 }
 for(int i=0;i<10;i++){
  float a=2.4*i+.16;
  V d=disk(a)*R(.9,1.79)+Y*(i==8?2.21:R(.72,1.71));
  fork(axis(1.647+.044*i),d,R(.078,.144),4);
 }
 F=f;
}
void trees(){
 oldTree({-2.084,-.039,-.367});
 seed=3218;
 for(int i=0;i<11;i++){
  float x=-15+i*3.2f+R(-.7,.7);
  tree({x,-.04,R(-10.31,-6.02)},R(4.5,7.68),i%3==1?0x789138:0x518048,false);
  tree({x+.43,-.04,R(10.51,15.17)},R(6.1,9.71),i%2?0x729539:0x508343,false);
 }
 for(int s:{-1,1}){
  for(int i=0;i<4;i++){
   tree({s*(7.2f+4*i),-.039,R(-.18,-1.78)},R(5.3,7.97),i%2?0x629539:0x678449,false);
   tree({s*(5.3f+4*i),-.039,R(4.51,6.57)},R(5.3,7.31),i%2?0x58864b:0x6f9840,false);
  }
 }
}
// Layered leaves and rounded tops, darker where the shoots come out of the soil.
void shrub(V p,float h,int hue){
 V center=p+Y*h*.58;
 oval(center,V(.38,.376,.372)*h,M(hue,LEAF).scale(.52),12,.143);
 for(int i=0;i<99;i++){
  V d=ball();d.y=max(-.638f,d.y);
  V root=center+d*(R(.325,.49)*h);
  for(int j=0;j<10;j++){
   V a=root+ball()*(h*.109);
   V t=disk(j*2.41+d.z);
   V u=(t*R(.4,1.1)+Y*R(.01,1.3)).unit()*R(.054,.122);
   V v=t.cross(Y)*R(.014,.031),b=a+u*.54+Y*.014;
   M m=M(hue,LEAF).scale((1+.44*d.y)*R(.38,1.285));
   quad(a,b+v,a+u,b-v,m);
  }
 }
}
void daisy(V p,float h,int type){
 V up=(Y+disk(R(0,TAU))*R(.26,1.32)).unit(),s=ortho(up),t=up.cross(s);
 V c=p+Y*h+disk(R(0,TAU))*(h*.33);
 M stem(0x71912d,LEAF);
 V mid=(p+c)*.5+disk(R(0,TAU))*.026;
 pipe(p,mid,.00155,stem,5,.0013,false);
 pipe(mid,c,.0013,stem,5,.001,false);
 for(int k=0;k<4;k++){
  V a=disk(k*2.37f+c.z*6);
  V b=mix(mid,p,k*.193f);
  V e=b+a*.047+Y*.028;
  quad(b,(b+e)*.5+a.cross(Y)*.008+Y*.007,e,(b+e)*.5-a.cross(Y)*.008+Y*.007,stem);
 }
 float l=R(.014,.031);
 int count=type?9:14;
 for(int j=0;j<count;j++){
  float a=j*TAU/count;
  V u=s*cos(a)+t*sin(a),v=u.cross(up);
  float len=l*R(.84,1.13);
  V r=c+u*len*.56+up*.004;
  V e=c+u*len+up*R(-.004,.011);
  v=v*len*(type?.196:.127);
  M m=M(type==0?0xfffbe6:type==1?0xf79089:0xffc549,LEAF).scale(R(.79,1.35));
  tri(c,r-v,r+v,m);quad(r-v,r+v,e+v*.55,e-v*.55,m);
 }
 oval(c+up*.003,{.006,.005,.006},type==2?0x9c4925:0xe9a634,8);
}
void garden(){
 // Lawn, a line of dark foundation planting, and tall flowering drifts.
 for(int i=-23;i<=23;i++){
  shrub({i*.683,-.036,-3+.17*sin(.66*i)},R(.604,.893),i%3==0?0x658834:0x648747);
  shrub({i*.725,-.042,9.21+.34*cos(.66*i)},R(.71,1.01),i%3==0?0x678c49:0x527d38);
 }
 for(int i=-19;i<20;i++){
  float x=i*.484f,z=abs(x)<2.29?-1.49:-.329;
  shrub({x,-.031,z+R(-.068,.083)},R(.394,.643),i%5?0x628a2e:0x809742);
 }
 for(int i=0;i<1210;i++){
  float x=R(-7,7),z=R(-2.25,.518);
  if((abs(x)<1.7&&z>-.89)||V(x+2.08,0,z+.367).len()<.36)continue;
  tuft({x,-.037,z},R(.12,.32),i%3?0x759337:0x55864a);
 }
 for(int i=0;i<670;i++){
  float x=R(-4.77,4.77),z=R(-1.55,.487);
  if(abs(x)<1.7&&z>-.91)continue;
  float a=fb(x*1.33,z*1.46);
  if(a<.395)continue;
  daisy({x,-.034,z},R(.235,.466),a<.497?0:a<.558?1:2);
 }
 for(int i=0;i<570;i++){
  float x=R(-5,5),z=R(3.32,3.71);
  tuft({x,-.04,z},R(.14,.248),0x7d9e3f);
  if(i%8==0)daisy({x,-.04,z},R(.157,.267),0);
 }
 for(int i=0;i<37000;i++){
  float x=R(-9,9),z=R(3.25,9.3),h=R(.055,.107);
  V p(x,-.042,z),t=disk(R(0,TAU));
  for(int j=0;j<4;j++){
   V q=p+ball()*.023;q.y=-.042;
   V dir=(t+ball()).unit();
   V v=dir.cross(Y)*.005;
   tri(q-v,q+v,q+Y*h+dir*.035,M(j&1?0x799d40:0x658c33,LEAF).scale(R(.61,1.3)));
  }
 }
 for(int i=0;i<200;i++){
  V a={R(-7,9),-.04,R(4.05,8.86)};
  if(fb(a.x*.65,a.z*.65,3)<.51)continue;
  for(int j=0;j<7;j++)daisy(a+disk(j*2.41)*R(.037,.22),R(.084,.142),0);
 }
 for(int i=-15;i<=15;i++){
  V p(i*1.16,-.04,9.798+R(-.29,.29));
  bush(p+Y*.367,.567,0x678137);
 }
 for(int i=-4;i<=4;i++){
  tree({i*3.79,-.042,R(17,19.8)},R(5.5,8.2),0x53864b,false);
  tree({i*3.71,-.042,-11.3},R(3.44,4.78),0x759344,false);
 }

}
}
