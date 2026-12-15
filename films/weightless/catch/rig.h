// Relative to the moving shot origin. Local frame = right / head / back.
struct Body {
 V p;float sc=1,bank=0,pitch=0,twist=0,t=0,knee=.2,split=.3,look=0,grip=0;
 bool young=false;
 V arm[2]={{-.57,-.4,.07},{.57,-.4,.07}};
 Frame basis;
 void orient(){
  V r(cosf(bank),sinf(bank),0),up(-r.y,r.x,0);
  V y=up*cosf(pitch)-Z*sinf(pitch),z=up*sinf(pitch)+Z*cosf(pitch);
  basis={p,(r*cosf(twist)+z*sinf(twist))*sc,y*sc,(z*cosf(twist)-r*sinf(twist))*sc};
 }
 V unit(float side){return basis.x*(side/sc);}
 V shoulder(float s){return basis.pt({s*.192f,.386,0});}
 void anchor(float side,V dest){p=dest-basis.vec(V(side*.192,.386,0));basis.o=p;}
 void reach(float side,V to){
  V d=to-shoulder(side);
  arm[side>0]=V(d.dot(basis.x),d.dot(basis.y),d.dot(basis.z))/(sc*sc);
 }
};
Body *who;
V centerHand[2];float errors[2];
void sleeve(float s,V sh){
 Body &q=*who;int index=s>0;
 V raw=q.arm[index];float length=raw.len();
 V axis=raw.unit(),guide=V(.43*s,-.82,.83);
 float palm=clamp(length,.253f,.672f),a=.306f,b=.375f;
 float along=(palm*palm+a*a-b*b)/(2*palm);
 V out=(guide-axis*guide.dot(axis)).unit();
 V el=sh+axis*along+out*sqrtf(max(0.f,a*a-along*along));
 V end=sh+axis*palm,d=(end-el).unit();
 if(index!=q.young)d=mix(d,axis,.79f*q.grip).unit();
 V wrist=end-d*.102f;
 V pp=(Y-d*d.y);if(pp.len()<.18f)pp=X-d*d.x;
 V top=pp.unit(),across=top.cross(d);
 M fabric(0x29222a,FABRIC),rib(0x151621,FABRIC),suede(0x463437,FABRIC);
 oval(sh,{.1,.103,.097},shell,24,.031);
 loft(sh,el,.092,.065,shell,1,.05,30,25);
 oval(el,{.07,.074,.069},sidecloth,22,.025);
 loft(el,wrist,.072,.049,shell,1,.06,36,32);
 loft(wrist-d*.068,wrist-d*.051,.058,.057,hem,1,.03);
 loft(wrist-d*.05,wrist+d*.027,.050,.046,rib,1,.03);
 loft(wrist-d*.038,wrist-d*.026,.053,.052,trim,1,.03);
 if(index!=q.young){
  centerHand[q.young]=F.pt(end);
  errors[q.young]=fabs(length-palm);
 }
 Frame orig=place(end,d,top,across);
 oval({-.041,0,0},{.076,.055,.041},fabric,24,.045);
 oval({-.039,0,.018},{.061,.049,.027},suede,24,.026);
 for(int j=0;j<4;j++){
  float y=(1.5f-j)*.025f,r=.016f-.0008f*j,l=.041f-.007f*abs(1-j);
  V root(-.012f,y,.006f),tip(l-.024*q.grip,y*(1.09f-q.grip*.16f),-.019f-.056f*q.grip);
  if(q.grip>.001){
   V mid=mix(root,tip,.51f)+V(.036*q.grip,0,.002);
   loft(mid,tip,r*.96,r*.83,suede,1,.02,10,4);oval(mid,V(r),fabric,12);
   tip=mid;
  }
  loft(root,tip,r,r*.86,rib,1,.03,12,5);
  oval(tip,V(r*.92),fabric,12);oval(root,V(.017),fabric,12);
 }
 V th(-.022,.049,-.029-q.grip*.034);
 loft({-.07,.024,0},th,.022,.019,suede,1,.03,14,5);oval(th,V(.019),fabric,14);
 F=orig;
}
