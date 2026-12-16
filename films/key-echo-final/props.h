// Radius in the XY plane. Form a continuous rounded lip between both faces.
void slab(V p,float w,float h,float depth,float r,M m){
 auto edge=[&](int i){
  i%=64;int s=i/16;float a=(s+(i%16)/15.f)*PI*.5;
  return V((s==0||s==3?1:-1)*(w*.5-r)+r*cos(a),(s<2?1:-1)*(h*.5-r)+r*sin(a),0);};
 V v=Z*(depth*.5);
 for(int i=0;i<64;i++){
  V a=p+edge(i),b=p+edge(i+1);
  quad(a-v,b-v,b+v,a+v,m);tri(p+v,a+v,b+v,m);tri(p-v,b-v,a-v,m);
 }
}
void tag(V p,float size,float angle,bool real){
 auto f=pose(p,0,0,angle);
 auto g=place({},X*size,Y*size,Z*size);
 M yellow=real?M(0xffae06):M(V(2,.82,.016),LIGHT);
 ring(Y*.019,X,Y,.0064,.0028,yellow,96);
 pipe(-Z*.003,Z*.003,.017,yellow,128);
 pipe(Z*.003,Z*.004,.013,M(0x152434),128);
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)
 oval({i*.004,j*.004,.004},{.001,.001,.0006},0x77939a,10);
 oval({0,.008,.004},.0014,M(V(.08,2,2),LIGHT));
 F=g;F=f;
}
void phone(){
 auto old=pose({.06+.007*sin(3*t),1.22+.004*sin(6*t),.68},.04,-.22,-.09+.02*sin(4*t));
 slab({},.076,.154,.011,.011,M(0xe2ad65,METAL));
 slab(Z*.006,.073,.151,.001,.01,0x060814);
 slab(Z*.0067,.069,.146,.0005,.008,M(V(.015,.052,.105),LIGHT));
 slab({0,.067,.007},.019,.004,.0005,.0019,0x040506);
 bool on=t>=4.25;
 M glow(V(.03,1.5,1.3),LIGHT);
 if(on)for(int j=0;j<3;j++)ring({0,.019,.0072},X,Y,.015+fmod((t-4.25)*.019+.006*j,.018),.00044,glow);
 tag({0,.019,.010},.61,0,false);
 slab({0,-.044,.0075},.055,.02,.0008,.009,on?M(V(2,.11,.04),LIGHT):glow);
 if(!on){
  box({-.006,-.044,.008},{.006,.006,.0008},iron);
  for(int j=0;j<3;j++)pipe({-.004,-.044,.008},{0,-.04-j*.004,.008},.0017,iron);
  for(float r:{.006f,.009f})for(int j=-8;j<8;j++){
   auto pt=[&](int k){return V(.002+r*cos(.1*k),-.044+r*sin(.1*k),.0084);};
   pipe(pt(j),pt(j+1),.0006,0x102330);
  }
 }else box({0,-.044,.0085},{.008,.008,.0005},cream);
 // Right hand grips the lower third, fingers wrap behind the handset.
 form({{.18,-.285,.13},{.097,-.147,.084},{.058,-.089,.05},{.052,-.071,.044}}, {.057,.046,.04,.039},knit,X,.93,26,28);
 form({{.06,-.084,.044},{.05,-.064,.032},{.046,-.033,.021},{.045,-.01,.013}}, {.026,.028,.023,.011},skin,X,.85,28,22);
 for(int i=0;i<4;i++){
  float y=-.061+i*.018;
  form({{.051,y,.015},{.051,y,-.006},{.032,y,-.016},{.006,y,-.016},{-.016-i*.005,y,-.014},{-.021-i*.005,y,-.012}},
  {.011,.010,.0086,.0083,.0076,.001},skin,Y,1,20,26);
  oval({-.013-i*.005,y,-.021},{.006,.005,.0018},0xe3ab8c,20);
 }
 float press=ramp(3.7,4.25)-ramp(4.34,4.66);
 V tip=mix(V(.035,-.014,.021),V(0,-.044,.015),press);
 form({{.054,-.056,.03},{.048,-.036,.037},mix(tip,V(.043,-.02,.034),.48),tip,tip-X*.006},{.017,.014,.011,.009,.002},skin,Z,.87,20,24);
 oval(tip+Z*.008,{.006,.005,.0017},0xe9b595,18);
 F=old;
}
