void camera(int i){
 shift=0;exposure=.77;
 switch(i){
 case 0:eye={-.09,1.164,3.55};target={-.144,.449,-.41};fov=60;break;
 case 1:eye={1.94,1.25,2.31};target={0,.239,-.137};fov=57;break;
 case 2:eye={-.06,2.42,1.47};target={0,.013,-.016};fov=73;break;
 case 3:eye={-.075,.673,.681};target={0,.052,.048};fov=58;break;
 case 4:eye={-.22,1.01,3.22};target={0,.484,-.6};fov=47;break;
 case 5:eye={-.29,1.23,.719};target={0,.027,-.017};fov=38;break;
 case 6:eye={.404,.74,.385};target={.673,.135,-.411};fov=39;break;
 case 7:eye={-.84,.614,-2.08};target={.296,.258,.355};fov=78;break;
 case 8:eye={-.84,.525,.28};target={.089,.158,-.134};fov=69;break;
 case 9:eye={.053,.707,.362};target={.053,.037,.018};fov=44;break;
 case 10:eye={.838,.155,1.286};target={.816,.024,.758};fov=56;break;
 case 11:eye={2.05,1.31,5.61};target={-.46,.625,-1.034};fov=63;break;
 case 12:eye={-.116,.405,.597};target={.079,.11,-.062};fov=54;break;
 case 13:eye={-.017,.51,.226};target={-.01,.063,-.207};fov=58;break;
 case 14:eye={.651,.871,-.102};target={-.011,.053,.011};fov=67;break;
 case 16:eye={-.83,1.21,3.19};target={-.072,.418,-.29};fov=66;break;
 case 17:eye={.305,.53,.55};target={.169,.072,.036};fov=26;break;
 case 18:eye={-.308,.423,.476};target={-.174,.074,.022};fov=29;break;
 case 19:eye={.28,.702,.42};target={.664,.177,-.435};fov=43;break;
 case 20:eye={.015,1.57,2.03};target={.004,.068,.061};fov=51;break;
 case 15:eye={.083,.978,2.13};target={0,.033,-.015};fov=72;break;
 default:exit(3);}
}
