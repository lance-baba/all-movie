// Material evaluation in head space. Skin relief follows the actor across cuts.
V portraitLight(V p,V n,V d,V c,V amb,float li,int k,float depth){
 V m=localHead(p)*1000;
 float x=m.x,y=m.y,z=m.z,u=abs(x);
 V halfV=(sun-d).unit();
 if(k==41){
 float sign=x>0?1:-1;
 V axis=irisDir(focus(T),sign);
 float r=x-30*sign-axis.x*12.4, h=y-1.24-axis.y*12.4;
 float radius=hypotf(r,h),theta=atan2f(h,r);
 float fiber=N(theta*28,radius*.54);
 V iris=mix(rgb(0x241714),rgb(0x764827),fiber*ease(6.1,4.1,radius));
 iris=mix(rgb(0x110e10),iris,ease(2.51,2.94,radius));
 V pigment=mix(iris,rgb(0xaa9b88),ease(5.8,6.52,radius));
 // Approximate a convex corneal cap. Highlight coordinates come from
 // the half vector projected into the character's current eye plane.
 float U=halfV.dot(cranial.x),H=halfV.dot(cranial.y);
 float glint=pulse(U*7.6,.72,x-30*sign)*pulse(H*7.6+.31,.72,y);
 float fill=pulse(-1.66,.87,r)*pulse(2.1,.43,h);
 V diffuse=ambient*.85+solar*(.086+.2*sat(sun.dot(-cranial.z)));
 return pigment*diffuse*c.x+solar*(glint*1.31*sat(-halfV.dot(cranial.z)))+V(.41,.43,.47)*fill;}
 if(k==39)return c*(amb+solar*(.13+.55*li));
 float mottling=fb(x*.076+z*.033,y*.079,4)-.48;
 float pore=(N(x*1.49+z*.5,y*1.62)-.5)*ease(3,.45,depth);
 float spot=ease(.77,.91,N(x*.84,y*.86))*pulse(-19,13,y)*pulse(42,19,u);
 c=c*V(1+.11*mottling,1+.26*mottling,1+.29*mottling)*(1+.063*pore-.21*spot);
 float oily=.32+.68*pulse(0,19,x)+.44*pulse(43,19,y);
 float cosL=n.dot(sun),visibility=li>0?1.f:0.f;
 if(depth<3&&cosL>-.18){
 V a=ortho(sun),b=a.cross(sun);visibility=0;
 for(int i=0;i<9;i++){
 float t=i*2.4f;
 V l=(sun+(a*cos(t)+b*sin(t))*(.069*sqrtf(i))).unit();
 auto shadow=ray(p+n*.00052,l,12);rtcOccluded1(actors,&shadow);
 if(shadow.tfar>0&&!blocked(p+n*.00052,l,32))visibility+=1/9.f;}}
 float diff=sat(cosL),red=sat((cosL+.36)/1.36);
 V wrap=V(red,.33*red+.67*diff,diff);
 V shade=(amb*.69+ambient*.28)*V(1.04,.96,.94);
 V spec=solar*visibility*(.026*powf(sat(n.dot(halfV)),19)+.055*powf(sat(n.dot(halfV)),77))*oily;
 float ear=pulse(77,7,u)*pulse(-14,23,y)*pulse(0,14,z);
 return c*(shade+solar*wrap*(.12+.72*visibility))+spec+solar*V(.112,.028,.009)*ear*sat(-cosL);
}
