void cast(){
 using kids::student;
 if(loc==2)student(1,{.04,0,.025},-.23,.07,1);
 if(loc==3)student(2,{-.256,0,.13},.44,.25,3);
 if(loc==4)student(0,{-.392,0,.104},.34,.23,2);
 if(loc==5){student(3,{-.33,0,.151},-.04,-.21);student(2,{.492,0,-.043},-.38,-.406);}
 if(loc==0){student(2,{-.328,0,.14},.51,.48);student(3,{.326,0,-.108},-.46,-.41);}
 if(loc==1){student(0,{-.46,0,.2},.36,.316);student(1,{.267,0,.058},-.38,-.3);}
}
void townCamera(int i){
 shift=0;exposure=loc==0?1.33:.728;
 if(i==5){
 switch(loc){
 case 0:eye={-1.292,1.27,-.264};target={-.974,.784,-.615};fov=48;break;
 case 1:eye={-1.309,1.307,1.633};target={-1.704,.82,.03};fov=51;break;
 case 2:eye={.786,.571,.891};target={.654,.247,.182};fov=39;exposure=.584;break;
 case 3:eye={-.83,.528,.616};target={-.764,.217,-.292};fov=39;exposure=.79;break;
 case 4:eye={.34,1.14,1.46};target={.619,.81,-.22};fov=38;exposure=.51;break;
 case 5:eye={-1.871,1.667,.851};target={-1.342,1.536,-.97};fov=45;break;
 }return;
 }
 if(loc>=2&&loc<=4){
  float y=loc==2?1.18:loc==3?1.47:1.05;float x=loc==2?.04:loc==3?-.256:-.392;
  exposure=loc==2?.593:loc==3?.742:.546;
  eye={.103,1.44,4.96};target={0,1.193,-.02};fov=67;if(loc==4){target.y=1.425;fov=71;}if(loc==2){eye.y=1.741;target.y=1.125;}if(loc==3){eye.y=1.088;target.y=1.282;}
  if(i==1)eye={-2.61,1.29,3.883};
  if(i==2){eye={.064,1.06,3.11};target={loc==3?.285f:loc==4?.112f:0,1.019,-.02};fov=loc==3?46:loc==4?45:38;}
  if(i==3){target={x,y-.09,.123};eye={x+(loc==2?.035:.365),y+.033,1.393};fov=23;}
  if(i==4){eye={1.34,1.49,2.41};target={.098,.865,0};fov=loc==4?54:38;if(loc==3){eye={-.094,1.35,2.51};target={.228,1.293,-.32};fov=51;}}
  return;
 }
 eye={.04,1.34,3.38};target={0,1.104,0};fov=79;
 if(loc==1){eye={-.31,1.16,5.37};target={0,1.65,0};fov=79;}
 if(i==1){eye={-1.97,1.31,2.58};target={0,1.19,-.55};fov=71;}
 if(i==2){eye={0,1.16,2.73};target={0,loc?1.042f:1.04f,0};fov=39;}
 if(loc==5){eye={-1.23,1.32,4.93};target={-.117,1.346,-.49};fov=66;if(i==1)eye={2.13,1.59,4.1};if(i==2){eye={-.69,1.41,3.97};target={-.572,1.378,-.46};fov=40;}if(i==3){eye={-.936,1.48,1.61};target={-.334,1.39,.15};fov=22;}if(i==4){eye={-.51,1.477,1.19};target={.49,1.363,-.043};fov=23;}return;}
 if(i==3||i==4){V p=loc==0?(i==3?V(-.328,1.45,.14):V(.326,1.565,-.108)):(i==3?V(-.46,1.03,.2):V(.267,1.17,.058));target=p-Y*.103;eye=p+V(i==3?.418:-.422,.021,1.03);fov=24;}
}
