void camera(){
 V at(-.133,0,0);float w=.43,angle=.98;
 if(t<1.5){w=.52-.08*ramp(0,1.5);angle=.5;}
 else if(t<3.666){w=.425-.089*ramp(1.55,2.8);}
 else if(t<6){at.x=-.055;w=.321;angle=.56+.27*ramp(4,5.6);}
 else if(t<9.25){at={0,.013,-.065f+.129f*ramp(7.13,8.69)};w=.481;angle=.89;}
 else if(t<10.75){at={-.146,.039,0};w=.739;angle=.46;}
 else if(t<13){at={-.17,.027,0};w=.51;angle=.644;}
 else if(t<16){at={.034,.042,0};w=.62;angle=.66;}
 else if(t<18){at={.096,.052,0};w=.673;angle=.53;}
 else{at={.137,.081,0};w=.66+.49*ramp(18,19.01);angle=.53+.26*ramp(18,19.01);}
 if(t>=18.625&&t<19.875){at={.394,.014,-.042};w=.32-.045*ramp(18.64,19.8);angle=.49;}
 target=at+base;eye=target+V(-.067*w,sinf(angle)*w,cosf(angle)*w);
 fov=1.58;exposure=.88;
}
