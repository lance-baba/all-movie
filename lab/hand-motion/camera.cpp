void camera(){
 target=origin+V(-.008,.112,0);
 V offset[]={V(.135,.163,.392),V(-.05,.149,.42),V(-.17,.197,.359)};
 eye=target+offset[frame/96];
 focusDist=(target-eye).len();fov=.60;
 exposure=.865;shift=0;iris=.00225;
}
