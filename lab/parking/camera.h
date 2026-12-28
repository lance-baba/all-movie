void camera(int i){
 shift=0;exposure=.795;
 switch(i){
 case 0:eye={-3.81,1.44,4.91};target={.064,1.089,-.93};fov=50;break;
 case 1:eye={3.87,1.44,4.36};target={-.08,1.091,-.89};fov=51;break;
 case 2:eye={0,1.31,2.69};target={0,1.042,.256};fov=53;exposure=1.05;break;
 case 3:eye={-.274,1.287,1.61};target={-.06,.884,.351};fov=59;exposure=1.07;break;
 case 4:eye={-1.62,1.214,3.91};target={-.042,1.02,-.144};fov=38;break;
 case 5:eye={.066,1.234,2.028};target={.026,1.064,.216};fov=45;exposure=.95;break;
 case 6:eye={.185,1.344,1.211};target={.214,.883,.304};fov=33;exposure=1.06;break;
 case 7:eye={-.188,.94,-.257};target={.403,1.15,2.1};fov=94;exposure=.76;break;
 case 8:eye={-1.43,.36,1.57};target={-.405,.592,.23};fov=58;break;
 case 9:eye={.135,1.08,1.833};target={.601,1.436,.528};fov=37;break;
 case 10:eye={.404,1.029,1.117};target={.05,.672,.54};fov=52;exposure=1.04;break;
 case 11:eye={-6.01,1.32,2.41};target={-.09,.87,-1.421};fov=47;break;
 case 12:eye={1.139,1.439,1.94};target={.11,.82,.091};fov=39;break;
 case 13:eye={-.339,1.52,1.41};target={-.55,1.049,.538};fov=44;break;
 case 14:eye={-.03,1.209,5.27};target={0,1.039,-.121};fov=52;break;
 case 15:eye={-.423,1.49,1.046};target={-.111,.762,.131};fov=67;exposure=.94;break;
 case 16:eye={-.03,1.461,2.341};target={0,.922,.242};fov=57;exposure=1.01;break;
 case 17:eye={-.624,.975,1.081};target={-.587,.992,.514};fov=53;break;
 default:exit(3);
 }
}
