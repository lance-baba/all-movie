void camera(int i){
 shift=0;exposure=.764;
 switch(i){
 case 0:eye={1.56,1.106,3.48};target={-.36,.734,0};fov=62;break;
 case 1:eye={-1.894,.928,2.394};target={.081,.544,-.044};fov=63;break;
 case 2:eye={4.058,1.077,2.004};target={-1.926,.977,.467};fov=63;break;
 case 3:eye={.555,.689,.683};target={.304,.572,.039};fov=58;exposure=.648;break;
 case 4:eye={1.261,1.087,3.38};target={-.234,.943,-.059};fov=42;break;
 case 5:eye={.724,.83,.751};target={.344,.506,.061};fov=39;exposure=.697;break;
 case 6:eye={1.622,.195,1.06};target={.71,.283,.086};fov=39;break;
 case 7:eye={-.399,1.26,-1.161};target={1.38,.727,3.593};fov=78;break;
 case 8:eye={-.684,.247,1.516};target={1.298,.236,.42};fov=64;break;
 case 9:eye={-1.416,.629,1.77};target={-1.426,.62,.13};fov=46;break;
 case 10:eye={-2.58,1.456,4.469};target={-.54,1.29,-.436};fov=67;break;
 case 11:eye={-1.227,.792,.726};target={-.766,.495,.018};fov=47;break;
 case 12:eye={.964,1.28,1.10};target={.342,.508,.047};fov=45;break;
 case 13:eye={-1.915,.327,1.023};target={-2.281,.268,.27};fov=47;break;
 case 14:eye={-1.312,.897,.583};target={-.965,1.376,5.315};fov=64;break;
 case 15:eye={.445,1.466,.307};target={.365,.46,.004};fov=56;break;
 case 16:eye={.44,.545,3.63};target={-.012,.476,.015};fov=40;break;
 default:exit(3);
 }
}
