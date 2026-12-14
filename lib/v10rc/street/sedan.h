// Fixed wheelbase and location of the master. Body, arches and bumper share a section.
void taxi(V pos,float angle){
 Frame old=place(pos,disk(angle),Y,disk(angle).cross(Y));
 M body(0x8a989f,CHASSIS),win(0x435460,MIRROR),black(0x10151b,PLAIN);
 M rubber(0x191b1c,ASH),tail(V(7.8,.06,.021),LIGHT),ruby(0x9d2014,CHASSIS);
 auto arch=[](float z){
  float d=min(abs(z+.912f),abs(z+3.691f));
  return d<.373f?.327f+sqrtf(.373f*.373f-d*d):.179f;
 };
 auto width=[](float z,float y){
  float end=powf(sat(abs(1+z/2.325f)),14);
  return .93f-.137f*end-.123f*sq((y-.56f)*2.21f)+.037f*expf(-sq((y-.736f)*14))+
    .031f*expf(-sq((y-.37f)*13));
 };
 auto shoulder=[](float z){return 1.036f-.174f*powf(sat(-z/4.65f),5)+.024f*sinf(z*1.88f);};
 auto side=[&](int s,float y,float z){return V(s*width(z,y),y,z);};
 box({0,.33,-2.305},{1.32,.27,4.43},black);
 for(int s:{-1,1}){
  for(int i=0;i<150;i++){
   float z=-4.65f*i/150.f,q=-4.65f*(i+1)/150.f;
   for(int j=0;j<20;j++){
    auto pt=[&](float l,int v){return side(s,mix(arch(l),shoulder(l),v*.05f),l);};
    quad(pt(z,j),pt(q,j),pt(q,j+1),pt(z,j+1),body);
   }
   for(int j=0;j<8;j++){
    auto pt=[&](float l,int v){
     V a=side(s,shoulder(l),l);
     float t=1-v*.125f;
     return V(a.x*t,a.y+.026f*(1-t*t),l);
    };
    quad(pt(z,j),pt(q,j),pt(q,j+1),pt(z,j+1),body);
   }
   if(arch(z)>.19||arch(q)>.19){
    V a=side(s,arch(z),z),b=side(s,arch(q),q);
    quad(a,b,b-X*(s*.23),a-X*(s*.23),black);
    pipe(a,b,.012,body,6,.012,false);
   }
  }
  for(float z:{-.912f,-3.691f}){
   V hub(s*.806,.326,z);
   pipe(hub-X*.106,hub+X*.106,.326,rubber,64);
   V cap=hub+X*(s*.107);
   ring(cap,Y,Z,.283,.011,rubber,40);
   ring(cap,Y,Z,.216,.014,chrome,40);
   pipe(cap,cap+X*(s*.005),.206,black,40);
   pipe(cap,cap+X*(s*.022),.073,metal,24);
   for(int k=0;k<12;k++){
    float a=TAU*k/12;V v=Y*cosf(a)+Z*sinf(a);
    beam(cap+X*(s*.02)+v*.056,cap+X*(s*.013)+v*.21,.027,.026,metal);
   }
  }
  for(float z:{-1.372f,-2.392f,-3.239f}){
   for(int j=0;j<14;j++){
    float y=.212+j*.054;
    pipe(side(s,y,z),side(s,y+.054,z),.006,black,6,.006,false);
   }
  }
  for(float z:{-1.531f,-2.582f}){
   V p=side(s,.88,z);
   oval(p,{.018,.045,.118},black,16);
   oval(p+X*(s*.012)+Y*.009,{.028,.021,.101},chrome,16);
  }
  oval({s*.953,1.14,-2.965},{.133,.066,.084},body,22);
  beam({s*.765,1.061,-2.97},{s*.94,1.112,-2.965},.054,.051,black);
 }
 // A continuous crown, with compound curvature across both windscreens.
 auto lid=[](int i,float u){
  const float z[]={-.53,-1.433,-2.567,-3.433},y[]={1.024,1.405,1.402,.997};
  const float w[]={.803,.663,.667,.784};
  return V(w[i]*u,y[i]+(i==1||i==2?.061:.03)*(1-u*u),z[i]+(i<2?1:-1)*.086*(1-u*u));
 };
 for(int i=0;i<3;i++)for(int j=0;j<40;j++){
  float u=j*.05f-1,v=u+.05f;
  quad(lid(i,u),lid(i,v),lid(i+1,v),lid(i+1,u),i==1||j<3||j>=37?body:win);
 }
 for(int s:{-1,1}){
  for(int i=0;i<3;i++)pipe(lid(i,s),lid(i+1,s),.025,body,12);
  V a=lid(0,s),b=lid(1,s),c=lid(2,s),d=lid(3,s);
  quad(a,b,c,d,win);
  beam(a,d,.021,.023,chrome);
  for(float u:{.33f,.60f})beam(mix(a,d,u),mix(b,c,(u-.31f)*2.53f),.05,.058,black);
  if(s==1)for(int j=1;j<11;j++){
   float t=j*.085;
   float end=mix(.665f,.563f,t);
   pipe({-end,1.058f+t*.412f,-.445f-t*.903f},{end,1.058f+t*.412f,-.445f-t*.903f},.002,black,4);
  }
 }
 // Rear deck recedes around the corners into a separate lower valance.
 auto rear=[&](float u,float y){
  return V(width(0,y)*u,y,.131f*(1-u*u)+.019f*cosf((y-.43f)*14)*(1-u*u));
 };
 for(int j=0;j<36;j++)for(int k=0;k<30;k++){
  float u=j/18.f-1,v=(j+1)/18.f-1,y=.18f+k*.0294f,h=y+.0294f;
  quad(rear(u,y),rear(u,h),rear(v,h),rear(v,y),k<3||k==11||k==25?black:body);
 }
 for(int s:{1,-1}){
  for(int j=0;j<24;j++){
   float u=s*(.334f+.026f*j),v=u+s*.026f;
   auto strip=[&](float y,float h,float z,M m){
    V a=Z*z;
    quad(rear(u,y)+a,rear(v,y)+a,rear(v,y+h)+a,rear(u,y+h)+a,m);
   };
   strip(.729,.176,.012,black);strip(.742,.149,.015,ruby);
   strip(.772,.017,.018,tail);strip(.835,.029,.018,tail);
   if(j>13&&j%2)strip(.77,.086,.021,tail);
  }
  lamp({s*.61,.819,.195},{3.1,.044,.012},Z,-.32,.065);
  V p(s*.55,.225,.086);
  pipe(p-Z*.1,p,.043,chrome,20);pipe(p,p+Z*.004,.038,black,20);
 }
 box({0,.61,.146},{.49,.148,.025},black);
 box({0,.61,.163},{.443,.113,.011},M(V(.76,.46,.102),LIGHT));
 label(49,{0,.611,.173},.375,.078,black);
 oval({0,.854,.143},{.061,.033,.014},chrome,16);
 box({0,1.49,-2.131},{.354,.098,.21},M(V(.87,.53,.173),LIGHT));
 label(36,{0,1.493,-2.021},.237,.065,black);
 F=old;
}
