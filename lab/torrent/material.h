if(k==61)return fog(V(.63,.84,.92)*(.72+.83*sat(n.dot(sun))),d,t);
if((k==58&&!aqua::baseline)||(k==49&&aqua::valley)){
 using namespace aqua;
 auto A=nodes[int(c.x)],B=nodes[int(c.y)],C=nodes[int(c.z)];
 float u=r.hit.u,v=r.hit.v,w=1-u-v;
 V uv=A.attr*w+B.attr*u+C.attr*v;
 V g=(A.normal*w+B.normal*u+C.normal*v).unit();
 if(g.dot(d)>0)g=-g;
 V a(uv.x,uv.y,1.7);
 if(k==49)a=V(.75*p.x+.25*uv.x,uv.y,p.y*.64);
 V shift(0,0,T*.7);
 float big=fractal(a*1.47+shift*.35);
 float small=fractal(a*6.3+shift);
 float fleck=fractal(a*22+shift,3);
 float lit=blocked(p+sun*.035,sun,188)?.12:1;
 V light=ambient*1.03+solar*(.21*lit);
 if(k==58){
    float opacity=sat(uv.z+.39*big+.32*small+.24*fleck);
    float froth=ease(.16,1.06,opacity+.21*small+.19*fleck+.1*big);
    float rim=1-sat(-g.dot(d));
    V liquid=mix(V(.043,.194,.221),V(.96,1.01,1),froth)*light;
    liquid=liquid*(.91+.31*small+.23*fleck+.31*big+.11*rim);
    if(secondary>=3)return fog(mix(V(.22,.35,.42),liquid,opacity),d,t);
    V refr=(d*.752-g*(sqrtf(.435+.565*powf(g.dot(d),2))+.752*g.dot(d))).unit();
    V through=raycolor(p+d*.025,(d+refr*(.055*opacity)).unit(),secondary+1);
    float extinction=1-expf(-opacity*1.45);
    return fog(mix(through,liquid,extinction),d,t);
 }
 float bubbles=fractal(V(p.x,p.y,p.z-3.84*T)*57,2);
 float edge=sat(uv.z*.42+.49*big+.42*small+.46*fleck+.36*bubbles-.24);
 V micro=V(small+.4*fleck,0,fractal(a*8+V(36,4,T)));
 g=(g+micro*(.19+.14*edge)).unit();
 if(g.y<0)g=-g;
 float cosI=sat(-g.dot(d));
 V ref=d-g*(2*d.dot(g));ref.y=abs(ref.y);
 V reflect=secondary?sky2(ref):raycolor(p+Y*.035,ref,1);
 float fr=.047+.93*powf(1-cosI,5);
 V trans=d*.75-g*(sqrtf(.4375+.5625*cosI*cosI)-.75*cosI);
 V q=p-Y*.03;
 auto hit=ray(q,trans,4);RTCRayHit rh{};rh.ray=hit;rh.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&rh);
 float depth=rh.ray.tfar;
 V bedCol=V(.22,.18,.1)*light;
 if(!secondary&&depth<3)bedCol=raycolor(q,trans,1);
 V tint=mix(V(.016,.073,.067),V(.025,.25,.204),lit*.7+.17*big);
 V water=mix(bedCol,tint,1-expf(-depth*1.68));
 float glint=powf(sat(ref.dot(sun)),246)*lit;
 V base=mix(water,reflect,fr)+solar*glint*1.8;
 V foam=V(.91,.98,1)*light*(.65+.32*small+.34*fleck+.35*bubbles);
 return fog(mix(base,foam,ease(.03,.94,edge)),d,t);
}
if(k==48&&aqua::valley){
 using namespace aqua;
 float l=fractal(p*.55),v=fractal(p*3.8f),fine=fractal(p*26);
 float seam=abs(noise(p.x*.31,p.y*2.7+.74*l,p.z*.55));
 float green=ease(.05,.62,l*.78+v*.5+fine*.27+n.y*.52);
 float damp=ease(2,.16,p.y-bed(p.z)+v*.26);
 V base=mix(V(.119,.107,.085),V(.061,.088,.029),green*(1-.92*damp));
 V norm=(n+V(v,l,fine)*.39).unit();
 float lit=blocked(p+n*.031,sun,220)?0:sat(norm.dot(sun));
 float ao=blocked(p+n*.021,(Y+n).unit(),1.7)?.32:1;
 V ink=base*(.92+.41*l+.36*v+.44*fine)*(1-.18*ease(.11,.01,seam))*(1-.41*damp);
 V gloss=solar*powf(sat((sun-d).unit().dot(norm)),104)*lit*damp*.75;
 return fog(ink*(ambient*(.97+.25*n.y)*ao+solar*lit)+gloss,d,t);
}
