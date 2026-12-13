float lensRadius=.0043;
void frame(int c){
 shift=0;exposure=.82f; lensRadius=.0031f;
 switch(c){
 case 0:eye={4.21,.857,7.817};target={-1.136,2.211,-2.997};fov=79;break;
 case 1:eye={-1.21,1.393,4.981};target={-1.917,2.548,-4.922};fov=91;break;
 case 2:eye={-5.95,1.42,.326};target={-4.57,1.31,-.044};fov=79;exposure=1.548;lensRadius=.0023;break;
 case 3:eye={1.48,.106,6.712};target={1.072,-.129,3.73};fov=71;exposure=1.092;lensRadius=.0064;break;
 case 4:eye={-1.893,.804,5.545};target={-3.704,.722,3.672};fov=66;exposure=1.03;lensRadius=.0069;break;
 default:exit(8);
 }
}
