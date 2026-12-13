// Shared camera, including the multiplier used to meter the shaded details.
float lensRadius;
void frame(int id){
 view(id);
 lensRadius=id==5?.00436f:id==3?.0048f:.0062f;
 exposure=.946f;
 if(id>=3)shift=0;
 if(id==3){eye={1.447,.747,.395};target={2.977,.304,-1.165};fov=58;exposure=2.367;}
 if(id==4){eye={1.684,.412,-4.34};target={-.097,.326,-6.26};fov=48;exposure=1.79;}
 if(id==5){eye={.183,.396,8.296};target={1.325,.053,7.246};fov=44;exposure=.814;}
}
