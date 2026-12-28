// The pivot sits near the base of the skull. Bend only the upper neck.
void groomHead(bool holding){
 const float yaw=holding?-.51f:-.19f, pitch=holding?.72f:.4f;
 Frame save=F;
 V pivot(-.017,1.621,.078),base(0,-.084,-.079);
 pose(pivot,yaw,pitch,holding?.055f:0);
 Frame orient=F; F=save;
 auto local=[&](V p){
  V rest=V(p.x*.76,1.60+p.y+.083,(p.z+.086)*.75+.035);
  float bend=smooth(sat((p.y+.176f)*10.2f+1.4f*sat((p.z+.043f)*22)));
  return mix(rest,orient.pt(p-base)-save.o,bend);
 };
 // The caller only translates. All hair and facial vertices share the same pose.
 FILE *fp=fopen("../actor.bin","rb");if(!fp)exit(11);
 struct T{V a,b,c,col;};T t;
 unsigned count=0;
 while(fread(&t,sizeof t,1,fp)==1){
  ++count;
  V p=(t.a+t.b+t.c)/3;
  bool scalp=p.y>-.022&&t.col.x<.141f&&(p.y>.054||p.z<-.032||abs(p.x)>.061);
  V c=t.col*V(.98f,1.15f,1.30f);
  c=c*(1-.27f*smooth(sat((-p.y-.052f)*18))*smooth(sat((-p.z+.012f)*22)));
  if(abs(p.y)<.012&&abs(abs(p.x)-.0319)<.018&&p.z>0&&c.z>.17)c=c*.19;
  if(scalp)c=c*V(.58,.68,.72);
  tri(local(t.a),local(t.b),local(t.c),M(c,SKIN));
  if(!scalp||p.y<.014f||R()>.46f)continue;
  V normal=((p-V(0,.017,-.078))*V(1.42,1,.86)).unit();
  V drift=V(p.x<.043?-.82:.34,.9,-1.13);
  if(p.z<-.09)drift=V(-.26,-1,-.63);
  if(abs(p.x)>.061)drift=V(.13,-.58,-1.1);
  V d=(drift-normal*normal.dot(drift)).unit();
  float len=R(.018,.059)*(.47f+.72f*smooth(sat((p.y-.016)*15)));
  float lift=R(.17,.43)*len;
  V side=normal.cross(d)*R(.00045,.0016);
  M tint=M(0x31251f).scale(R(.34,1.38));
  V a=p-normal*.002,b=p+d*len*.46+normal*lift,c1=p+d*len-normal*len*.074;
  V l=local(a-side),r=local(a+side);
  for(int k=1;k<=6;k++){
   float u=k/6.f;
   V q=mix(mix(a,b,u),mix(b,c1,u),u);
   V L=local(q-side*(1-u*u)),H=local(q+side*(1-u*u));
   quad(l,r,H,L,tint);l=L;r=H;
  }
 }
 fclose(fp); if(count!=197120)exit(12);
}
