// Ray integrate daylight through a broken, finite cloud deck. No screen-space clouds.
float deckBase(){return zone==2?4140.f:zone==3?1160.f:1130.f;}
float moisture(V p){
 float b=deckBase(),z=(p.y-b)/(zone==2?1130.f:zone==3?395.f:718.f);
 if(z<=0||z>=1)return 0;
 V q=p*(zone==2?.0007f:.00107f);
 float cover=fb(q.x*.56f+4,q.z*.67f,4);
 float w=fbm(q*V(1.33,1.87,1.39),6);
 float fray=fbm(q*V(12,16,15),4);
 w+=.25*(fray-.54)+.14*(noise(q*41)-.5);
 float mass=.46*cover+.54*w-(zone==2?.535:zone==3?.554:.46);
 return remap(-.009,.122,mass-.075*sq((z-.4)*2.25))*remap(0,.17,z)*remap(1,.6,z);
}
V skyLayer(V bg,V d,float far,int idx){
 if(flags&16||d.y<.007||far<350)return bg;
 float t0=(deckBase()-eye.y)/d.y;
 float thick=zone==2?1130:zone==3?395:718;
 float stop=min(far,t0+thick/d.y);
 if(stop<=t0)return bg;
 float step=(stop-t0)/72;
 V sum;float tr=1;
 float mu=suncos(d);
 V sky=zone==2?V(.48,.59,.753):V(.58,.32,.225);
 V beam=zone==2?V(1.89,1.87,1.84):V(1.62,1.06,.53);
 float j=hash2(idx,137);
 for(int i=0;i<72&&tr>.008;i++){
  V p=eye+d*(t0+step*(i+j));float rho=moisture(p);
  if(rho<.001f)continue;
  float tau=0;
  for(int t=0;t<5;t++)tau+=moisture(p+sun*(thick*(.05+.21*t)));
  float T=expf(-rho*step*.0052f);
  float l=expf(-tau*.74f);
  V col=sky*(.55+.53*l)+beam*(l*(.73+.64*powf(mu,17))*(flags&32?.06:1));
  sum=sum+col*(tr*(1-T));tr*=T;
 }
 return mix(bg,sum+bg*tr,expf(-t0*.000039));
}
float skyShadow(V p){
 if(flags&16||flags&4)return 1;
 float h=deckBase()-p.y;
 float thick=zone==2?1130:zone==3?395:718;
 float tau=0;
 for(int j=0;j<5;j++)tau+=moisture(p+sun*((h+thick*(.1+.2*j))/sun.y));
 return .36f+.64f*expf(-tau*.63f);
}
