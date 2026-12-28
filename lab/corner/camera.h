void camera(int i){
 shift=0;exposure=loc?.509:1.28;
 eye={loc?-.535f:.295f,1.368,4.111};target={0,loc?1.319f:1.242f,-.12};fov=76;
 if(i==1){eye={loc?1.78f:-1.68f,1.439,2.897};target={0,1.114,-.19};fov=75;}
 if(i==2){eye={.002,1.24,loc?3.448f:3.045f};target={0,loc?1.204f:1.087f,.01};fov=32;}
 if(i==3){eye={.512,1.531,.988};target={-.427,1.63,.056};fov=21;}
 if(i==4){eye={-.504,1.566,.956};if(loc)exposure=.419;target={.417,1.534,.048};fov=21;}
 if(i==5){eye={loc?-.198f:.089f,loc?1.615f:1.051f,loc?.725f:.888f};target={loc?.143f:-.141f,loc?1.031f:1.133f,.226};fov=loc?36:41;}
 if(i==6){
  eye={loc?-.125f:1.161f,.168,.794};target={loc?-.254f:.449f,.172,.424};fov=30;
  if(loc){eye={.67,1.453,1.709};target={1.41,.778,.685};fov=38;};
 }
 if(i==7){eye={loc?-.741f:.766f,1.283,.837};target={loc?-.329f:.329f,loc?1.039f:.984f,.361};fov=29;}
}
