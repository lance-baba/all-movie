 // Outside: layered foliage on branches. Leave gaps for daylight.
 // Neighbouring sunlit plaster facade and slate roof beyond the courtyard.
 for(int i=-2;i<=1;i++){
  float x=i*4.3f,h=1.29+R(-.32,.42);
  box({x,h-1.98,-12},{4.2,4,1.4},M(0xe7d8b9,PLASTER));
  for(int j=-1;j<=1;j++){
   V p(x+j*1.12f,h-.81,-11.28);
   box(p,{.65,1.27,.034},0x38505a);trim(p,.68,1.32,.08,walnut);
   for(int k=-2;k<=2;k++)box(p+Y*(k*.244)+Z*.028,{.646,.022,.046},walnut);
  }
  for(int k=-22;k<=22;k++){
   V p(x+k*.098,h,-11);
   pipe(p,p+V(0,.63,-1.2),.061,0x526270,8);
  }
  pipe({x-2.2,h+.65,-12.21},{x+2.2,h+.65,-12.21},.09,0x2b3441,12);
 }
 for(int j=0;j<3;j++){
  V base(-6.8+j*3,-1.84,-8-j*.23);
  for(int i=0;i<12;i++){
   V p=base+V(R(-2.05,1.78),R(1.72,4.2),R(-1.04,.83));
   V q=base*.57+p*.43+V(.15,.43,.12);
   pipe(base,q,.065,ebony,8,.032);pipe(q,p,.033,ebony,8,.008);
   for(int k=0;k<460;k++){
    V f=p+ball()*R(.17,1.21);
    V a=ball()*.079,b=ball()*.046;
    M m=M(i%3?0x63812f:0xc68c2d,LEAF).scale(R(.4,1.14));
    quad(f-a,f+b,f+a,f-b,m);
   }
  }
 }
