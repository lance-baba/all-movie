void lantern(V a,float r){
 pipe(a-Y*r*1.52,a+Y*r*2.45,r*.062,bronze,5);
 oval(a,V(1,1.26,1)*r,glow({1.74,.44,.088}),20);for(int i=0;i<12;i++) {V d=disk(i*TAU/12);for(int j=-4;j<4;j++){auto pt=[&](float x){return a+(d*cosf(x*.27)+Y*1.26*sinf(x*.27))*r;};pipe(pt(j),pt(j+1),r*.026,bronze,4);}}
 for(int j:{1,-1})pipe(a+Y*j*r,a+Y*j*r*1.22,.56*r,gold,8);
 pipe(a-Y*r*1.18,a-Y*r*2.39,r*.116,vermilion,5);}
void roof(V p,float w,float h,int count,bool near=false){
 Frame old=place(p);
 for(int i=0;i<count;i++){
 float l=TAU/count,a=l*i+.5*l;
 V A=disk(a),B=disk(a+l);
 auto node=[&](float u,float v){
 float q=powf(abs(2*u-1),3.5);
 return mix(A,B,u)*(w*(.16+.84*v))+Y*(h*((1-v)*(1-v)+.381*q*v*v));};
 int n=near?56:24;
 for(int k=0;k<n;k++){
 float u=float(k)/n,r=float(k+1)/n;
 for(int j=0;j<7;j++){
 float v=j/7.f,t=(j+1)/7.f;
 V a=node(u,v),b=node(r,v),c=node(r,t),d=node(u,t);
 quad(a,b,c,d,blacktile.scale(.86+.34*hash2(k,i)));
 if(k==0||near||k%2==0)pipe(a,d,k?.044:w*.013,k?M(0x53616a,SHINGLE):gold,5,-1,false);}
 V x=node(u,1),y=node(r,1);
 beam(x,y,.18,.18,gold);quad(x,y,y-Y*.36,x-Y*.36,vermilion);
 beam(x-Y*.36,y-Y*.36,.098,.094,bronze);
 if(near){V key=(x+y)*.5;beam(key-Y*.44,key*.78-Y*.24,.085,.093,::old);oval(key-Y*.205,V(.082),bronze,7);}}
 V tip=node(0,1);
 curve(tip,tip+A*w*.12,tip+A*w*.16+Y*h*.12,tip+A*w*.157+Y*h*.39,w*.021,gold);
 if(near)lantern(tip-Y*1.22,.31);
 }
 pipe(Y*h-Y*.04,Y*h,w*.167,bronze,count);
 F=old;
}
void temple(V p,float size,int count,bool near=false){
 Frame back=place(p,X*size,Y*size,Z*size);
 for(int i=0;i<count;i++){
 float k=1-.44*i/count;
 float w=5.5*k;
 Frame base=place(Y*4*i);
 pipe(-Y*.18,Y*.21,w*.76,stone,8);
 pipe(Y*.22,Y*3.48,w*.57,vermilion,8);
 pipe(Y*3.18,Y*3.69,w*.691,bronze,8);
 for(int j=0;j<8;j++){
 V n=disk((j+.5)*TAU/8),u=Y.cross(n);
 V a=n*w*.533+Y*1.93;
 panel(a,u*w*.342,Y*2.22,glow({.27,.109,.041}));
 for(int b=-2;b<=2;b++)box3(a+u*b*.069*w+n*.067,u*.069,Y*2.43,n*.079,ebony);
 for(int b:{-1,1})box3(a+Y*b*.73+n*.075,u*w*.39,Y*.078,n*.095,ebony);
 V r=disk(j*TAU/8)*w*.69;
 pipe(r,r+Y*3.58,.18,vermilion,8);
 for(float y:{.37f,2.76f,3.05f,3.32f})pipe(r+Y*y,r+Y*(y+.106),.225,gold,8);
 for(int l=0;l<3;l++)box3(r+Y*(3+l*.21),u*(.61+l*.27),Y*.19,n*(.48+l*.29),l==1?gold:jade);
 if(i!=0){
 V z=disk((j+1)*TAU/8)*w*.73;
 beam(r+Y*.86,z+Y*.86,.103,.1,vermilion);
 for(int l=0;l<6;l++)pipe(mix(r,z,l/6.f),mix(r,z,l/6.f)+Y*.86,.045,vermilion,5);}
 }
 roof(Y*3.51,w*1.04,(i==count-1?3.12:1.64)*k,8,near);
 F=base;}
 float y=count*4+1.08;
 pipe(Y*y,Y*(y+3.7),.236,gold,8,.018);
 for(int j=0;j<5;j++)pipe(Y*(y+j*.47),Y*(y+j*.47+.17),.57-.086*j,gold,12);
 oval(Y*(y+2.34),V(.27),ember,8);
 F=back;
}
void isle(V p,float r,float h,bool waterfall=false){
 crags(p,r,h);
 auto point=[&](float u,float v){
 V d=disk(u);
 float t=(.48+.88*fb(d.x*3+p.x,d.z*3+v*1.62,4))*(1-v*.43-.57*v*v*v);
 return p+d*r*t-Y*h*v*(.82+.29*N(d.x*5+p.x,d.z*4)) + X*(v*v*.23*r);};
 for(int i=0;i<96;i++){
 float a=TAU*i/96,b=TAU*(i+1)/96;
 tri(p,point(a,0),point(b,0),M(0x464535,ROCK));
 for(int j=0;j<12;j++){
 float u=j/12.f,v=(j+1)/12.f;
 quad(point(a,u),point(b,u),point(b,v),point(a,v),M(0x666359,ROCK));}
 V pos=point(a,.04);
 curve(pos,pos-Y*3,pos-Y*6+X*.48,pos-Y*R(1,h*.68),.044,M(0x456440),5);}
 for(int i=0;i<20;i++){
 V q=p+disk(i*2.4)*r*R(.68,.83);
 karst(q-Y*1.03,V(r*.105,1.19,r*.11),0x56514b,32);
 if(i%4==1)twig(q,Y*R(2.1,4.64)+ball(),.234,3,i%3?0xcb3322:0x476139);}
 if(waterfall)for(int i=0;i<23;i++){
 V q=p+Z*r*.996+X*(i-11)*.26;
 V a=q+Z*2.06-Y*R(1,2);
 quad(q-Z*4,q-Z*4+X*.3,a+X*.3,a,M(0xaff4ff,25));
 V b=a-Y*R(55,82)+X*2.15;
 quad(a,a+X*.3,b+X*.33,b,M(0xb9dae6,25));}
}
void arch(V p,float k,bool fancy){
 Frame old=place(p,X*k,Y*k,Z*k);
 for(int j:{-1,1}){
 for(float x:{5.5f,11.5f}){
 V a=X*j*x;float h=x>6?8:12;
 pipe(a-Y*2,a+Y*(h+1.5),.524,vermilion,12);
 for(float y:{0.f,.67f,h-1,h})pipe(a+Y*y,a+Y*(y+.37),.651,gold,12);
 box(a,{2.2,1.54,2.2},stone);box(a+Y*h,{1.74,1,1.74},bronze);
 lantern(a+Y*(h-2)+Z*1.46,.46);}
 box({j*8.5f,8,0},{7.85,1.36,1.43},vermilion);
 roof({j*9.f,8.52,0},6,2,4,false);}
 box({0,11.58,0},{14,.78,1.81},vermilion);
 for(float h:{10.7f,12.36f})box({0,h,0},{15,.18,1.97},gold);
 for(int i=-6;i<=6;i++)box({float(i),12.47,0},{.61,1.28,2.7},bronze);
 roof({0,12.9,0},10.9,3.9,4,fancy);
 ring({0,11.63,1.13},X,Y,1.326,.12,gold);
 ring({0,11.63,1.145},X,Y,.83,.054,ember);
 F=old;
}
