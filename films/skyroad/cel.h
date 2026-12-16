// Warm reflected light, a soft graphic shadow and a narrow sun-facing edge.
V cel(V p,V n,V d,V c,V amb,float li,int k){
 V m=localHead(p)*1000;
 V h=(sun-d).unit();
 float rim=powf(1-sat(-n.dot(d)),3);
 float l=n.dot(sun);
 V skyDir=V(.74,.52,.36).unit();
 float skyWrap=ease(-.51,.83,n.dot(skyDir));
 float key=sat((l+.15)*1.35f);
 float visible=li>0?1.f:0.f;
 V bounce=ambient*.61+amb*.39;
 if(k==41){
 float side=m.x>0?1:-1;
 V aim=irisDir(focus(T),side);
 float x=m.x-side*31-aim.x*13,y=m.y-2-aim.y*11;
 float r=hypotf(x,y*.88);
 float fibers=sin(atan2f(y,x)*37+sin(r*.71));
 V iris=mix(rgb(0x241728),rgb(0xd67c2a),ease(3,-7,y));
 iris=iris*(1+.12*fibers)+V(.24,.11,.025)*pulse(6.5,1.1,r)*ease(1,-4,y);
 iris=mix(iris,rgb(0x281827),ease(7,8.6,r));
 iris=mix(rgb(0x100d1c),iris,ease(3.9,4.6,r));
 V eye=mix(iris,rgb(0xffefe3),ease(8.75,9.25,r));
 float hx=clamp(h.dot(cranial.x)*6.f,-4.f,4.f);
 float hy=clamp(h.dot(cranial.y)*5.f,1.8f,4.f);
 float light=3.2*pulse(hx,1.44,x)*pulse(hy,1.3,y)+1.5*pulse(-hx,.72,x)*pulse(-3,.86,y);
 return eye*c*(bounce*.73+V(.45)+solar*(.026+.106*li))+V(light);}
 if(k==39)return c*(V(.52)+bounce*.71);
 if(k==44||k==42){
 if(k==42)c=rgb(0x151522);
 // Broad reflection follows the skull, fine reflection follows each lock.
 V cap=cranial.vec(V(m.x*1.24,m.y-16,m.z).unit());
 float sheen=pulse(.42+.07*sin(.055*m.x),.137,cap.dot(cranial.y)+.24*h.dot(cranial.y)-.16);
 float glint=powf(sat(h.dot(n)),19);
 float edge=rim*ease(-.43,.65,l);
 float outline=powf(1-sat(-cap.dot(d)),4)*ease(136,105,m.y)*ease(-32,12,m.y);
 return solar*(.105*outline*ease(-.49,.29,cap.dot(sun))*(.54+.46*abs(n.y)))+c*(bounce+V(.59)+solar*li*.69)
 +V(.025,.029,.051)*sheen*(.24+.76*abs(n.dot(cranial.z)))
 +solar*((.017+glint)*(.027f+.021f*visible))
 +(ambient*.082+solar*(.046*visible+.018))*edge;}
#ifdef JADE_PROFILE
 // Diffuse lower-face bounce, keeping eye and fringe shadows intact.
 if(refineProfile){
 float jaw=ease(-31,-68,m.y)*ease(-115,-96,m.y)*ease(-40,-72,m.z);
 visible=mix(visible,.56f,jaw*.88f);
 li=mix(li,.56f*sat(l),jaw*.88f);
 bounce=mix(bounce,ambient*.87f,jaw*.75f);
 }
#endif
 float cheek=pulse(42,24,abs(m.x))*pulse(-21,19,m.y);
 float shade=1-.28*ease(18,62,m.y)*ease(-48,-86,m.z)-.11*pulse(31,20,abs(m.x))*pulse(5,11,m.y);
 c=c*shade;
 V base=mix(V(.55,.33,.36),V(.97,.84,.78),ease(-.35,.57,l));
 float blush=cheek*ease(-58,-81,m.z);
 V fill=bounce*(.25+.42*skyWrap)+base*(.27+.27*skyWrap+.06*n.y)+V(.047,.013,.006)*blush;
 V direct=solar*(.022+.19*li+.11*key*visible);
#ifdef BREEZE
 // Compress highlights only on skin; preserve the eyes and sky.
 V skin=c*V(.87,.708,.59)*(fill+direct*.69);
 skin=skin/(1+.48*skin.x);
 return skin+solar*(visible*.023*powf(sat(h.dot(n)),26))+
 (V(.046,.024,.015)+solar*(.052*ease(-.42,.15,l)+.066*key*visible))*rim;
#endif
 return c*(fill+direct)+solar*(visible*.085*powf(sat(h.dot(n)),26))
 +(V(.085,.046,.032)+solar*(.105*ease(-.42,.15,l))+solar*(.18*key*visible+.016))*rim;
}
