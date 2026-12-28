#pragma once
// Removable elements included for the bounce bake, animated in the film.
void pads(float lift=0){
 auto f=pose({0,.727f+.442f*lift,-1.526f+.068f*lift},0,-.14+.19*lift,-.145*lift);
 M c(0x747e73,LINEN);
 home::pad({}, {.343,.258,.12},c,true);
 for(int s:{-1,1})oval({s*.152,.008,.112},{.014,.014,.008},c.scale(.66),16);
 F=f;
}
void basePad(){
 home::pad({0,.384,-1.241},{1.02,.105,.358},M(0x767d70,LINEN),false,0);
 pads();
}
void doors(float u){
 for(int s:{-1,1}){
  float at=s*(.348f+.696f*u);
  const M satin(0x9da5a0,METAL);
  box({at,1.121,-.027},{.695,2.237,.038},satin);
  for(int a:{-1,1})box({at+.34f*a,1.12,-.003},{.012,2.23,.015},iron);
  box({at,2.223,.003},{.675,.024,.011},iron);
  for(float h:{.16f,2.08f})for(int r=0;r<3;r++)box({at,h+r*.012f,-.005f},{.683,.003,.008},M(0x656864,METAL));
  for(int a:{-1,1})box({at+.296f*a,1.126,-.005},{.004,2.22,.009},M(0x778585,METAL));
 }
}
void hall(){
 sun=V(-.84,.55,.31).unit();
 M warm(0xb6a898,CONCRETE),rail(0x454944,METAL),bronze(0xd2ab78,METAL);
 M birch(0xcc9a71,WOOD),pine(0x245956,PLASTER),white(0xf3e5ca,PLASTER);
 box({0,-.08,.55},{8,.145,6.2},rail);
 for(int z=-3;z<5;z++)for(int i=-4;i<=4;i++)
  box({i*.807, -.009,.4035+z*.807},{.805,.018,.805},M(0xc8b599,CONCRETE).scale(.96+.07*hash2(i,z)));
 box({0,2.965,1.46},{7.6,.13,3.35},white);
 box({0,1.5,3.38},{7.6,3.2,.14},white);
 for(int s:{-1,1}){
  for(int j=0;j<4;j++)for(int i=0;i<5;i++)box({s*(1.214+.772*j),.303+.604*i,.046},{.769,.601,.085},warm.scale(1+.08*hash2(i,j)));
  box({s*2.218,.081,.102},{2.77,.162,.038},rail);
  box({s*.77,1.185,.058},{.16,2.37,.214},rail);
  box({s*.79,1.18,.179},{.096,2.36,.028},bronze);
  box({s*.705,1.121,.153},{.018,2.25,.082},chrome);
  for(int j=0;j<10;j++)box({s*(1.49+j*.056),1.535,.151},{.039,2.74,.131},birch);
  box({s*2.85,1.503,.05},{1.63,2.85,.21},pine);
  box({s*1.731,1.716,.237},{.147,.523,.131},rail);
  for(int i:{-1,1})oval({s*1.731,1.714+i*.262,.239},{.078,.079,.075},M(V(3.7,2.77,1.63),LIGHT),24);
 }
 box({0,2.655,.052},{1.69,.572,.097},white);
 box({0,2.334,.059},{1.705,.193,.215},rail);
 box({0,2.355,.176},{1.668,.04,.03},bronze);
 box({0,2.429,.119},{.364,.143,.053},charcoal);
 for(int j:{-1,1})pipe({0,2.461,.152},{j*.046,2.412,.152},.009,M(V(1,3.11,1.86),LIGHT));
 box({1.006,1.142,.148},{.178,.495,.066},rail);
 for(int s:{-1,1}){
  V p(1.006,1.14+.091*s,.185);
  pipe(p,p+Z*.011,.05,chrome,32);
  ring(p+Z*.011,X,Y,.049,.003,s==-1?M(V(.32,2.2,1.97),LIGHT):bronze,32);
  for(int i:{-1,1})pipe(p+Z*.014+Y*(.012*s),p+Z*.014+V(i*.019,-.012*s,0),.004,charcoal);
 }
 for(int i=0;i<5;i++)box({0,.003,-.03+i*.027},{1.395,.006,.017},i%2?iron:chrome);
 box({0,2.316,-1.004},{2.22,.102,2},white);
 box({0,1.12,-1.832},{2.223,2.25,.115},rail);
 box({0,1.137,-1.765},{2.08,2.082,.031},birch);
 for(int s:{-1,1}){
  for(int j=1;j<=4;j++)box({s*j*.211,1.124,-1.744},{.012,2.072,.01},rail);
  box({s*1.091,1.152,-.911},{.085,2.3,1.827},M(0x8c8e86,METAL));
  box({s*.906,1.126,-.126},{.403,2.26,.062},rail);
  pipe({s*.83,.956,-1.747},{s*.83,.956,-1.65},.019,iron);
  box({s*.57,2.25,-.97},{.076,.038,1.38},M(V(4.82,4.32,3.71),LIGHT));
  box({s*.989,1.18,-1.717},{.026,2.024,.023},M(V(3,2.12,1.16),LIGHT));
 }
 pipe({-.939,.951,-1.654},{.939,.951,-1.654},.027,chrome,22);
 box({0,.001,-.95},{2.13,.01,1.835},M(0x6c7475,CONCRETE));
 // Tall corridor window, oak bench, potted broadleaf and shadows on stone.
 box({3.68,1.48,1.52},{.1,3.04,3.26},pine);
 for(int j=0;j<4;j++)box({-3.37,1.45,j*1.105},{.086,2.9,.064},charcoal);
 panel({-3.39,1.51,1.644},Z*3.42,Y*3,M(0x354048,GLASS));
 for(int j=-1;j<=1;j++)box({-3.343,1.45+j*1.4,1.61},{.09,.07,3.42},charcoal);
 for(int i:{-1,1})box({2.58+i*.42,.211,.371},{.059,.424,.386},rail);
 box({2.58,.456,.371},{1.194,.08,.434},birch);
 sprig({-1.483,0,.472},1.33,11,porcelain);
 sprig({2.05,.002,.78},.817,8,ashWood);
}
