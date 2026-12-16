void blade(float power,int level=0){
 M hue=level?ember:ice;
 M edge=M(mix(V(.31,.28,.2),V(.74,.86,.99),power),METAL);
 M steel=M(mix(rgb(0x60473b),rgb(level?0xad752a:0x3b7388),power),METAL);
 for(int j:{1,-1}){
 auto pt=[j](float z,float f){return V(j*.089*f*(1-.36*z),.026*(1-f),-z);};
 for(float u:{0.f,.68f}){
 float v=u==0?.68f:1;M m=u==0?steel:edge;
 quad(pt(0,u),pt(0,v),pt(1.22,v),pt(1.22,u),m);
 tri(pt(1.22,u),pt(1.22,v),{0,.008,-1.48},m);}
 for(int i=0;i<11;i++){
 float z=i*.096+.1;
 V q=pt(z,.16)+Y*.004;
 tri(q,q+V(j*.018,.001,.048),q+Z*.022,power>.18?hue.scale(power*.69f):bronze);
 }
 }
 pipe({0,.027,0},{0,.026,-1.325},.005,power>.1?hue.scale(power):bronze,5,.001);
}
void riding(float t,float power,float shake,float lift){
 V a=rightV,b=upV,f=dirV;
 float side=shake*(.041*sin(t*5)+.017*sin(t*11))+.027*sinf(1.65*t);
 V o=eye-b*(.32*fov)+f*.23+a*side;
 V v=(f+b*(.039*fov+lift+.013*sin(3*t)+shake*.057*sin(7*t))+a*side*2).unit();
 V u=v.cross(b).unit();
 Frame old=place(o,u,u.cross(v),-v);blade(power,scene>3||(scene==3&&t>6.9));F=old;
}
void whale(V p,float size,float phase,V along){
 V side=along.cross(Y).unit();Frame old=place(p,side*size,side.cross(along)*size,-along*size);
 auto pt=[&](float u,float ang){
 float r=powf(max(.00001f,1-u*u),.48f)*(.207-.141*u)+.023;
 return V(cosf(ang)*r,.76*r*sinf(ang)+.14*u*u*sinf(phase-3*u),u);};
 for(int i=0;i<36;i++)for(int j=0;j<36;j++){
 float s=-1+i/18.f,t=j*TAU/36;
 M h(sinf(t)<-.41?(j%2?0xb7c6b5:0x879f90):0x0d304d);
 quad(pt(s,t),pt(s+1/18.f,t),pt(s+1/18.f,t+TAU/36),pt(s,t+TAU/36),h.scale(.8+.32*hash2(i,j)));
 }
 for(int j:{-1,1}){
 V head=pt(-.55,j>0?-.21f:PI+.21);
 oval(head,{.024,.021,.035},ember,8);
 for(int i=0;i<32;i++){
 V a=pt(-.86+i*.046,j>0?-.33f:PI+.33);
 oval(a,V(.005+.005*hash2(i,j)),ice,6);}
 V root=pt(-.31,j>0?-.22:PI+.22);
 for(int k=0;k<2;k++){
 V a=k?pt(.94,0):root,b=a+V(.27*j,.05,.17),c=a+V(.79*j,.24*sin(phase),.56);
 if(k){a.x=0;b=a+V(.18*j,.06,.05);c=a+V(.55*j,.19,.36);}
 for(int i=0;i<16;i++){
 auto e=[&](float x){return mix(mix(a,b,x),mix(b,c,x),x);};
 float u=i/16.f,v=u+.0625;V r=e(u),s=e(v);
 quad(r,s,s+Z*(1-v)*.189,r+Z*(1-u)*.189,k?M(0x37677a):M(0x598595));
 pipe(r,s,.005,ice,4);}
 }}
 F=old;
}
void twig(V p,V d,float r,int n,int hue){
 V e=p+d;pipe(p,e,r,old,6,r*.63,false);
 if(!n){
 if(hue)for(int i=0;i<44;i++){
 V a=e+ball()*R(.1,.76),b=ball(),c=ball();float lum=R(.56,1.39);
 if(scene!=0){tri(a,a+b*.28,a+c*.32,M(hue,LEAF).scale(lum));continue;}
 V base=mix(e,a,.77f);
 V mid=base+(b+Y*.12)*.107,tip=mid+b*.107-Y*.052,side=b.cross(c).unit()*.059;
 M leaf=M(hue,LEAF).scale(lum*(.8+.27*b.y));
 quad(base,mid+side,tip,mid-side+Y*.016,leaf);
 if(i%3==0)pipe(e,base,.004,old,3,.001,false);
 }
 return;}
 for(int k=0;k<3;k++)twig(e,(d.unit()+ball()*R(.66,1.38)+Y*.18).unit()*d.len()*R(.51,.83),r*.55,n-1,hue);
}
void peaks(float bound,float start,int hue){
 for(int i=0;i<90;i++){
 float s=R(-90,590),x=R(bound,285)*(i%2?1:-1);
 if(s>start+150)x*=R(.02,1);
 float r=R(13,47),h=R(.54,1.37)*min(142.f,abs(x)*.68f+max(0.f,s-start)*.5f);
 auto p=[&](int a,int b){
 float l=b/18.f,t=TAU*a/32;V u=disk(t);float n=fb(u.x*3+i,l*1.33+u.z*3,4);
 return V(x,-34,-s)+Y*(l*(h+34)*(1+.18*n))+u*(r*(1.46-l)*(.43+n)*sat((1-l)*9));};
 for(int j=0;j<18;j++)for(int k=0;k<32;k++)
 quad(p(k,j),p(k+1,j),p(k+1,j+1),p(k,j+1),M(hue,ROCK));
 }}
