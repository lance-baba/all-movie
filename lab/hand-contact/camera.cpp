void camera(){
 target=origin+V(-.008,.112,0);
 V offset[]={V(.135,.163,.392),V(-.05,.149,.42),V(-.17,.197,.359)};
 if(frame<288)eye=target+offset[frame/96];
 else {
  target=origin+V(.171,.131,-.057);
  eye=target+V(-.104,.284,.765);
 }
 focusDist=(target-eye).len();fov=frame<288?.60:.543;
 exposure=.865;shift=0;iris=.00225;
}
