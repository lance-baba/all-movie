// Soft bands, amber irises and blue-black hair. No external textures.
V cel(V p,V n,V d,V c,float li,int k){
 V m=localHead(p)*1000;
 if(k==41){
 float side=m.x>0?1:-1;
 V aim=irisDir(focus(T),side);
 float x=m.x-side*31-aim.x*13,y=m.y-2-aim.y*11;
 float r=hypotf(x,y*.88);
 V iris=mix(rgb(0x24182a),rgb(0xd68438),ease(3,-7,y));
 iris=mix(iris,rgb(0x251725),ease(7,8.6,r));
 iris=mix(rgb(0x130f1c),iris,ease(3.4,4.3,r));
 V eye=mix(iris,rgb(0xfff8ef),ease(8.75,9.25,r));
 float light=2.8*pulse(-3,1.57,x)*pulse(3,1.57,y)+1.7*pulse(4,.85,x)*pulse(-3,.92,y);
 return eye*c*(ambient*.71+V(.53)+solar*.11)+V(light);}
 if(k==39)return c*(V(.58)+ambient*.6);
 V h=(sun-d).unit();
 float rim=powf(1-sat(-n.dot(d)),3);
 if(k==44||k==42){
 if(k==42)c=rgb(0x161621);
 float band=pulse(65+7*sin(.046*m.x),8,m.y);
 return c*(ambient+V(.65)+solar*li*.68)+V(.024,.027,.047)*band*(.22+.78*abs(n.z))
 +V(.046,.056,.089)*powf(sat(h.dot(n)),14)+V(.086,.11,.17)*rim*.38;}
 float l=n.dot(sun);
 float shade=1-.26*ease(18,62,m.y)*ease(-48,-86,m.z)-.11*pulse(31,20,abs(m.x))*pulse(5,11,m.y);
 c=c*shade;
 V base=mix(V(.60,.40,.45),V(.98,.91,.88),ease(-.21,.44,l));
 return c*(ambient*.43+base*.58+solar*(.043+.32*li))+
 V(.1,.06,.045)*powf(sat(h.dot(n)),22)+V(.16,.106,.065)*rim;
}
