#pragma once
namespace suv {
const M body(0x43767b,17),onyx(0x18232a,METAL),edge(0x121920),black(0x12181b),wheelmat(0x242830,28),plastic(0x30383a,28),felt(0x5c6569,29),lining(0x626f72,28),leather(0x996449,30),silver(0xa7b1b0,METAL),tint(0x617476,GLASS),rubber(0x202629,28),crimson(0xa51718,METAL),red(0xef3220),iv(0xffdca2);
const float floorY=.674f,up=1.60f;
const V hinge(0,1.669,.255);
// Rounded solid with cylindrical edges and spherical corner patches.
void soft(V p,V size,float r,M m,int n=5){
 r=min(r,.499f*min({size.x,size.y,size.z}));
 V a=size*.5f-r;
 for(int k=0;k<3;k++){
  V u=k==0?X:k==1?Y:Z,v=k==0?Y:k==1?Z:X,w=u.cross(v);
  float b=a.dot(u),c=a.dot(v),d=a.dot(w);
  for(int s:{-1,1}){
   panel(p+w*(s*(d+r)),u*(2*b),v*(2*c),m);
   for(int t:{-1,1}){
    V center=p+u*(s*b)+v*(t*c);
    for(int j=0;j<n;j++){
     float f=PI*.5f*j/n,g=PI*.5f*(j+1)/n;
     V q=center+(u*(s*cosf(f))+v*(t*sinf(f)))*r;
     V h=center+(u*(s*cosf(g))+v*(t*sinf(g)))*r;
     quad(q-w*d,q+w*d,h+w*d,h-w*d,m);
    }
    if(k==0)for(int l:{-1,1})grid([&](float f,float g){
     f*=PI*.5;g*=PI*.5;
     return center+Z*(d*l)+V(cosf(f)*cosf(g)*s,sinf(f)*cosf(g)*t,sinf(g)*l)*r;},m,n,n);
   }
  }
 }
}
}
