// Anatomical grip: the four fingers reach under the handle, the thumb crosses above.
void gripHand(){
 V hub(.194,-.020,.054);
 V palm=hub+V(.021,-.003,-.03);
 form({palm+V(.064,.025,-.006),palm+V(.029,.0,-.001),palm,palm+V(-.038,0,0),palm+V(-.052,0,.002)},
      {.029,.041,.041,.031,.011},skin,Y,.49,32,34);
 for(int i=0;i<4;i++){
  float width=(1-.09*abs(i-1));
  V a=hub+X*((i-1.5)*.0208);
  V u=a+V(.004,-.012,-.029),v=a+V(.003,-.031,-.009);
  V p=a+V(0,-.028,.013),q=a+V(-.004,-.012,.0285);
  V end=a+V(-.009,.011-.004*abs(i-1),.029);
  form({u,v,p,q,end,mix(q,end,1.27f)},{.013,.011,.011,.0098,.0089*width,.001},skin,X,.99,26,34);
  V n=mix(q,end,.85)+Z*.0081;
  Frame old=place(n,X,Y+X*(-.21),Z);
  oval({},{.0059*width,.007,.0016},0xdca48b,28);
  stroke3({-.004,.004,.001},{0,.006,.0014},{.004,.004,.001},.00046,0xf4dacc,.00048,8);
  F=old;
  for(float t:{.004f,.006f})stroke3(q-X*.005+Z*.008-Y*t,q+Z*.011-Y*t,q+X*.005+Z*.008-Y*t,.00024,0x986452,.00023,7);
  if(i==2){
   V d=(p-u).unit(),x=d.cross(X).unit();
   for(float j:{-.002f,0.f,.002f})ring(v+d*j,x,d.cross(x),.0116,.00126,gilt,44);
  }
 }
 V a=hub+V(.04,.028,-.027),b=hub+V(.004,.034,-.001),c=hub+V(-.029,.032,.023),d=hub+V(-.052,.019,.026);
 form({a,b,c,d,mix(c,d,1.27f)},{.021,.017,.013,.0105,.001},skin,Z,.96,28,28);
 Frame old=place(mix(c,d,.81f)+Z*.0098,(d-c).unit(),V(.51,-.86,0),Z);
 oval({},{.008,.0064,.0022},0xe1ae97,24);F=old;
}
