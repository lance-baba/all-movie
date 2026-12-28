// Folded gingham from kit::gingham, shortened in both directions by the fold.
// The lifted edge bends on an arc, the flat region stays pinned to the worktop.
float liftEdge(){return S(-2,6)-S(7,14);}
V clothAt(float x,float z){
 float a=liftEdge(),d=.2385*z,cut=.1565f-.020f*x;
 float bend=min(cut,d);
 float theta=1.48f*a;
 float u=bend/cut;
 float reach=cut*(u+(sinf(theta*u)/max(.00001f,theta)-u)*sat(1000*theta));
 float y=cut*(1-cosf(theta*u))/max(.00001f,theta);
 float fold=(.0013f+.005f*a*(1-u))*cosf(11*x+4*u)*sinf(3.14*u);
 return V(-.618+.148*x,.007+
 (cut*(1-cosf(theta))/max(.00001f,theta)-y)+fold,-.065+(cut-reach)-(d>cut?d-cut:0));
}
V tab(){return clothAt(.39,0);}
void napkin(){
 int slot=home::bind(home::Weave);
 for(int i=0;i<45;i++)for(int j=0;j<72;j++){
  int a=((i+1)%9<4)+(j%9<4);
  M m(a==2?0x903627:a?0xd98b62:0xffecd2,slot);
  float x=i/45.f,z=j/72.f,w=(i+1)/45.f,v=(j+1)/72.f;
  auto A=clothAt(x,z),B=clothAt(w,z),C=clothAt(w,v),D=clothAt(x,v);
  V h=Y*.0058;
  quad(A,B,C,D,m);
  quad(A-h,B-h,C-h,D-h,m.scale(.76));
  if(!i)quad(A,D,D-h,A-h,m);
  if(i==44)quad(B,C,C-h,B-h,m);
  if(!j)quad(A,B,B-h,A-h,m);
  if(j==71)quad(C,D,D-h,C-h,m);
 }
}
void pinch(V p){
 float gap=.006+.014*S(12,18);
 
 form({p+V(-.023,.051,-.091),p+V(-.018,.038,-.058),p+V(0,.036,-.035),p+V(.009,.029,-.018)},
 {.028,.042,.04,.029},flesh,X,.53,28,26);
 form({p+V(.011,.034,-.051),p+V(.028,.024,-.026),p+V(.027,gap+.006,.01),p+V(.019,gap+.003,.016)},
 {.015,.014,.01,.006},flesh,X,1,16,17);
 for(int i=0;i<4;i++){
  float x=.009-i*.016;
  form({p+V(x,.029,-.031),p+V(x-.002,.022,-.011),p+V(x-.003,.006,.009),p+V(x,-gap-.004,.01),p+V(x+.002,-gap,0)},
   {.011,.0095,.0085,.007,.005},flesh,X,1,15,18);
 }
}
