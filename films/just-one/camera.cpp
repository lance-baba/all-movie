void camera(){
 exposure=1;
 auto lens=[](V focus,V offset,float h){target=focus;eye=focus+offset;fov=h/offset.len();};
 if(t<1.5)lens({-.025,1.590,.184},{.57,.058,.72},.612+.13*ramp(.75,1.5));
 else if(t<40/12.f)lens({.04,1.389,.24},{-.08,.136,1.4},1.17);
 else if(t<6||t>=11.5)lens({0,1.14,.1},{0,.07,3.26},3.66-.38*ramp(4,6)+.28*ramp(11.5,13));
 else if(t<8)lens({0,1.602,.125},{.15,.026,.93},.483+.24*ramp(6.85,7.92));
 else lens({.038,1.309,.4},{-.21,.162,.94},.732-.219*ramp(9.9,11.5));
}
