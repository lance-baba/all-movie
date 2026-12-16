void meshHead(){
 auto &face=faceModel();
 static float age=getenv("HM_AGE")?sat(atof(getenv("HM_AGE"))):0;
 float lift=screenTest?ease(.39,.69,T)*ease(1.54,1.03,T):pulse(17.97,.82,T);
 float smile=screenTest?ease(1.72,2.45,T):pulse(21.15,1.41,T);
 float blink=focus(T).blink;
 auto &p=face.xyz;auto &normal=face.normal;
 static bool correct=!getenv("HM_RAW");
 for(int i=0;i<int(p.size());i++){
 auto &v=face.shape[i];
 p[i]=mix(v[0],v[1],age)+v[2]*blink+(v[3]*(lift*.48)+v[4]*(.22*smile))*(1-blink)
 +v[5]*(.73*lift)+v[6]*(.4*lift)+v[7]*(.125*smile)+v[8]*(.49*smile)+v[9]*(.089*lift)+v[10]*(.08*smile);
 if(correct){
 // Use neutral landmarks so the mask follows the same tissue on both faces.
 V b=v[0]*1000;
 float side=b.x>0?1.f:-1.f;
 float cheek=pulse(39,18,abs(b.x))*pulse(-39,23,b.y)*ease(-60,-81,b.z);
 p[i]=p[i]+V(.00064*side,.00236,-.00112)*(cheek*smile*(1+.075*side))
          -v[8]*(.104*smile);
 // Keep the lower neck inside the collar while the head turns.
 float tuck=ease(-103,-148,b.y);
 p[i].x*=1-.43*tuck;
 p[i].z=mix(p[i].z,.012f,.51*tuck);
 }
 normal[i]=0;}
 if(getenv("HM_TRACE")){
 static FILE *log=fopen(getenv("HM_TRACE"),"wb");
 if(!log||fwrite(p.data(),sizeof(V),p.size(),log)!=p.size())exit(3);}
 face.first=sets[0].tri.size();
 for(auto q:face.quads){
 V a=p[q[0]],b=p[q[1]],c=p[q[2]],d=p[q[3]],mid=(a+b+c+d)*.25;
 V n=(c-a).cross(d-b);
 for(int k:q)normal[k]=normal[k]+n;
 V base=face.shape[q[0]][0]*1000;
 float x=abs(base.x),y=base.y,z=base.z;
 V tint=rgb(0xbf8868);
 tint=mix(tint,rgb(0xb85743),.31*pulse(43,17,x)*pulse(-21,18,y));
 tint=tint*(1-.24*pulse(30,18,x)*pulse(1,9,y));
 M m(tint,43);
 if(mid.y>.073||(mid.z>.035&&mid.y>-.044))m=braid;
 quad(a,b,c,d,m);}
 for(int sign:{-1,1}){
 oval({sign*.03,0,-.078},{.0155,.0155,.0155},M(V(.82),41),54);
 auto brow=[&](float t){
 float x=(.011+.045*t)*sign,y=.012+.007*sin(2.88*t)+.004*lift;
 float z=-.06;
 for(auto m:p){
 if(abs(m.x-x)<.0035&&abs(m.y-y)<.004)z=min(z,m.z);}
 return V(x,y,z-.0005);};
 for(int j=0;j<65;j++){
 float t=j/65.f;V o=brow(t);
 for(int k=0;k<4;k++){
 V a=o+Y*((.0044-.003*t)*(hash2(j,k)-.5));
 curve(a,a+X*sign*.002+Y*.002,a+X*sign*.004+Y*.002,a+X*sign*.006+Y*(.003-.005*t)+Z*.003,.00038,braid,5,.12);}}
 }
}
