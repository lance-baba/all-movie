const M rust(0x8c5636,RUST),oxide(0xb03319,ENAMEL),jade(0x307674,ENAMEL),nickel(0x94938c,ALLOY),coal(0x181b1c),ochre(0xe0a029,ENAMEL);
void cable(V a,V b,V c,V d,float r,M m,int count=22){
 V p=a;
 for(int i=1;i<=count;i++){
  float t=i/float(count),s=1-t;
  V q=a*(s*s*s)+b*(3*s*s*t)+c*(3*s*t*t)+d*(t*t*t);
  pipe(p,q,r,m,8);p=q;
 }
}
void flange(V a,V axis,float r,M paint){
 V l=ortho(axis),v=axis.cross(l);
 pipe(a-axis*r*.24,a+axis*r*.24,r,paint,40);
 pipe(a-axis*r*.032,a+axis*r*.032,r*1.01,iron,40);
 for(int i=0;i<12;i++){
  float t=TAU*i/12;
  V p=a+(l*cosf(t)+v*sinf(t))*(r*.846f);
  pipe(p-axis*r*.318,p+axis*r*.318,r*.081,nickel,6);
 }
}
