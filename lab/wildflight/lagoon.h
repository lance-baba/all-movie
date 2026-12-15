V leaves(Hit& h,V p,V d){
 V n=h.normal;
 float f=fbm(p*.83,4),l=fbm(p*3.71,3),g=fb(p.x*.034,p.z*.036,3);
 V grad=V(noise(p*1.4+X),noise(p*1.3+Y),noise(p*1.6+Z))-V(.5);
 V v=(n*.135+Y*.53+grad*2.14).unit();
 float lit=sat(v.dot(sun)+.06);
 if(!(flags&4)&&blocked(p+sun*.039,sun,7210))lit*=.064;
 float ao=flags&4?1:(blocked(p+Y*.012,Y,9)?.35:1);
 V chlor=mix(V(.006,.029,.014),V(.148,.258,.069),remap(.25,.81,g+.32*(f-.5)));
 V c=h.mat.k==BARK?V(.061,.052,.032):mix(chlor,h.mat.c,.24);
 if(flags&2)c=V(.067,.088,.029);
 else c=c*(.34f+1.02f*remap(.24,.74,l)+.58f*(f-.33));
 V key=V(1.698,1.58,1.18)*(lit*(flags&32?.1:1));
 return c*(key+V(.223,.286,.31)*ao);
}
V lagoon(V p,V d){
 float x=p.x,z=p.z;
 float swell=fb(x*.069,z*.22,3);float a=ripple(x,z);
 V n=V((ripple(x+.035,z)-a)*.72+.21*(swell-.5),1,(ripple(x,z+.035)-a)*.68+.23*(fb(x*.13,z*.07,4)-.5)).unit();
 float eta=1/1.333f,mu=max(0.f,-d.dot(n));
 V transmitted=d*eta+n*(mu*eta-sqrtf(1-eta*eta*(1-mu*mu)));
 Hit floor;
 float l=floor.find(p-Y*.009,transmitted,68)?floor.t:68;
 V q=p+transmitted*l;
 float coral=fb(q.x*.081,q.z*.079,5),scale=fb(q.x*.011,q.z*.014);
 float shoal=remap(.41,.62,.57*coral+.43*scale);
 float fine=fb(q.x*.39,q.z*.47,4);
 V bottom=mix(V(.93,.846,.675),V(.048,.097,.065),shoal*remap(.51,1.91,-q.y));
 if(!(flags&2))bottom=bottom*(.41+fine*1.08+.27*coral);
 V k(.278,.105,.073);
 float path=l+max(0.f,-q.y)*1.18;
 V transmit(expf(-k.x*path),expf(-k.y*path),expf(-k.z*path));
 // Silt and submerged rock accumulate at the cliff foot.
 float shore=remap(4.7,.11,-q.y);
 float rock=remap(.19,.69,coral*.42+fine*.4+.18*fb(q.x*.053,q.z*.079));
 bottom=mix(bottom,V(.033,.076,.063),shore*(.38+.62*rock));
 float T=expf(-l*.077f);
 float lit=(flags&4||!blocked(p+Y*.046,sun,3200))?1:.182f;
 float stream=fb(.007*x-.012*z,.014*z,4);
 V deep=mix(V(.001,.019,.045),V(.003,.079,.145),stream),clear(.005,.361,.333);
 V scatter=mix(deep,clear,T)*V(.67,1.06,1.17);
 V c=(bottom*transmit*V(.78,1.37,1.731)+scatter*(V(1)-transmit))*(lit*(flags&32?.2:1));
 float breaker=remap(1.12,.099,-q.y+fine*.36)*remap(.446,.76,coral*.46+fine*.54);
 breaker+=.75*remap(.66,.09,abs(-q.y+2.6*(fine-.5)-.97))*remap(.35,.65,fine);
 float streak=fb(x*.148+z*.168,z*1.73+3*swell,4);
 float crest=remap(.75,.92,streak+.34*(swell-.5));
 c=c*(.88+.26*streak);
 c=mix(c,V(.91,1.42,1.66)*lit,sat(breaker+crest*.37f));
 if(!(flags&1)){
  V r=d-n*(2*n.dot(d));
  float fres=.021+.979*powf(1-mu,5);
  V ref=atmosphere(r)*(.43+3.35*remap(.41,.72,fb(r.x*4,r.z*4,4)));Hit hh;
  if(hh.find(p+Y*.049,r,3300)&&hh.mat.k!=WATER&&hh.face>=personEnd)ref=V(.031,.089,.044);
  c=mix(c,ref,fres)+V(14,12,11)*powf(sat(r.dot(sun)),890)*lit;
 }
 return c;
}
