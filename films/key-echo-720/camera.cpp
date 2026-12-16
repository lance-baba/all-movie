void camera(){
 exposure=.86;
 if(t<2.5){eye={-.89,1.25,-.25};target={-1.02,.66,-1.22};fov=1.19;}
 else if(t<5.25){eye={.074,1.31,1.003};target={.06,1.22,.68};fov=.796-.113*ramp(2.5,4.22);}
 else if(t<7.583){eye={-.079,1.16,2.46};target={-.104,.938,.61};fov=1.139;}
 else if(t<9.083){eye={.164,1.595,1.446};target={.36,1.525,.61};fov=.67;}
 else if(t<10.833){eye={-.272,1.319,1.963};target={walk(),1.338,.644};fov=1.014;}
 else if(t<13.166){eye={walk()+.15,1.16+.28*rise(),1.432};target={walk()+.126,1.049+.284*rise(),.76+.2*rise()};fov=.795-.107*rise();}
 else{eye={.05,1.63,2.5};target={.037,1.32,.61};fov=1.095;}
 if(t>=2.5){eye=F.pt(eye);target=F.pt(target);}
}
