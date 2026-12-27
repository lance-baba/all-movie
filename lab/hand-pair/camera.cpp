void camera(){
 target=origin+V(-.008,.145,0);
 eye=target+V(-.082,.402,.547);
 focusDist=(target-eye).len();
 fov=.511;exposure=.865;shift=0;iris=.0022;
}
