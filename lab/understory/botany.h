// Local leaf coordinates, in units of the midrib. Fold individual lobes,
// leaving the outline visible in shadow and in reflection.
void blade(V a,V d,V across,M m,int form){
 V u=d.cross(across).unit();
 float len=d.len();
 static const float maple[][2]={{-.08,.32},{.12,.27},{.19,.51},{.32,.41},{.52,.57},{.475,.364},{.63,.31},{.458,.17},{.71,.19},{.69,.104},{1,0}};
 static const float ivy[][2]={{-.08,.17},{.027,.371},{.18,.413},{.223,.32},{.434,.504},{.493,.248},{.728,.185},{1,0}};
 static const float leaf[][2]={{.114,.112},{.287,.175},{.56,.161},{.694,.131},{1,0}};
 auto pts=form==2?maple:form==1?ivy:leaf;
 int n=form==2?11:form==1?8:5;
 V base=a+d*.29f+u*(len*.052f);
 float bend=sinf(a.dot(V(54,32,73)));
 for(int sign:{-1,1}){
  V prev=a;
  for(int i=0;i<n;i++){
   float x=pts[i][0],y=sign*pts[i][1];
   V q=a+d*x+across*y+u*(len*(.184f*x*x*bend-.161f*fabsf(y)+.073f*y*bend));
   tri(base,prev,q,m.scale(.897f+.129f*x+.051f*sign));
   prev=q;
  }
 }
}
// Each distant limb narrows all the way to a fork.
void forkTip(V a,V v,float r,int n){
 V b=a+v;
 pipe(a,b,r,trunk,5,r*.53f,false);
 if(!n)return;
 for(int k=0;k<2;k++){
  V d=(v.unit()+ball()*R(.4,1.063)+Y*.213f).unit()*v.len()*R(.55,.77);
  forkTip(b,d,r*.557f,n-1);
 }
}
