bool watchshot(){return t>=7.5&&t<12.5;}
void camera(){
 V dest(0,1.573,.22);float height=1.78;
 if(t>=2.8333&&t<4.1666){height=.61-.12*ramp(2.85,4);dest={0,1.595,.27};}
 if(t>=5.1666&&t<7.5){height=1.11-.27*ramp(5.2,7.5);dest={-.154,1.59-.12*ramp(5.7,7.4),.31};}
 if(watchshot()){height=1.70;dest={0,1.632,.22};}
 if(t>=14.1666&&t<16.75){height=.68-.136*ramp(14.4,16.7);dest={0,1.59,.31};}
 if(t>=16.75&&t<18.5){height=.64;dest={.298,1.55,.22};}
 if(t>=18.5){height=.68+1.10*ramp(18.5,19.68);dest={.048*(1-ramp(18.5,19.68)),1.43+.143*ramp(18.5,19.68),.22};}
 eye={dest.x,1.54,2.74};target=dest;fov=height/2.52;
}
