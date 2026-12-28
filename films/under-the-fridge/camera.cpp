// One level camera. The second movement goes past the working end of the probe.
void camera(){
 float a=S(1.72,8.92),b=S(8.95,13.6),c=S(15.0,19.4),d=S(20.06,27.38),e=S(27.42,29.21);
 float f=S(30.26,37.73),g=S(35.47,42.02),k=S(41.81,44.98);
 V start(-.126,.236,1.271);
 V lens=start+V(.162,-.16,-.725)*a+V(.036,-.02,-.168)*b
     +V(.027,.024,.108)*c+V(.012,-.032,-.555)*d+V(-.024,-.004,-.046)*e
     +V(-.008,.026,.706)*f+V(-.198,.185,.672)*g+V(-.011,.018,-.076)*k;
 float yaw=.069-.099*a-.069*b-.042*c-.005*d+.017*e+.03*f+.119*g+.032*k;
 float pitch=.058+.033*a-.029*b+.021*c-.038*d+.031*e+.009*f-.018*g-.038*k;
 float see=S(14.35,19.36)-S(19.96,25.44);
 float hero=S(21.77,27.52)-S(30.68,36.91);
 lens=lens+V(.064,.037,.008)*hero+V(-.052,.045,0)*(S(4.41,9.61)-S(21.49,25.86));
 pitch+=.251*hero+.068*(S(4.41,9.61)-S(21.49,25.86));
 yaw-=.289*hero-.076*(S(4.41,9.61)-S(21.49,25.86));
 lens=lens+V(-.167,.119,.537)*see;
 yaw-=.026*see;
 pitch-=.026*see;
 eye=lens+floorOrigin;
 V dir=turn(PI-yaw)*cosf(pitch)-Y*sinf(pitch);
 float front=H(1.9,4.55);
 V subject=mix(V(-.032,.145,.29),mouthPos,front);
 subject=mix(subject,deep,H(11.96,13.49));
 subject=mix(subject,V(-.061,.03,.117),B(19.8,2.1)*.79);
 subject=mix(subject,V(-.053,.026,-.311),B(23,1.91)*.62);
 subject=mix(subject,cargo(),H(25.3,28));
 subject=mix(subject,V(-.045,.205,.28),S(38.62,41.9));
 subject=mix(subject,handle()+V(-.031,.070,.055),see*.85);
 focusDist=max(.121f,(subject-lens).dot(dir));
 target=eye+dir*focusDist;
 fov=.643-.051*a+.085*b+.026*c-.021*d-.015*e+.009*f+.013*g-.017*k-.18*hero+.044*(1-a);
 iris=.0031-.0017*a-.00047*b-.00049*d+.00062*f+.00198*g;
 exposure=.94+.17*a+.18*d-.16*f-.19*g;shift=0;
}
void perform(){
 actor();kitty();
 ruler();probe();nut(nutPos(),spinNut(),.55*S(41.0,42.11));
 led=headCenter()+floorOrigin+Y*.009-toProbe()*.006;
 beamDir=-toProbe();ledGain=H(18.93,19.19)-S(38.31,39.21);
 screenOff=handle()+floorOrigin+V(-.03,.092,.086);
}
