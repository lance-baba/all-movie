void camera(){float shakeOffset=cell.x+.68-.18*phase(7.5,9.25);
 exposure=.84;
 if(t<1.92){float p=phase(0,1.04);eye={-1.05,.62-.392*p,-.12-.257*p};target={-.86+.09*sin(t*3),.4-.24*p,-1.11};fov=1.24-.15*p;exposure=.62-.17*p;}
 else if(t<3.75){eye={-.379,.195,-.404};target={-.799,.108,-1.01};fov=.93;exposure=.51;}
 else if(t<7.25){eye=speaker+V(.13,.192,.387)*(1-.18*phase(3.75,7.25));target=speaker;fov=1.12;}
 else if(t<9.75){eye=V(-.68+.18*phase(7.5,9.25),.105+.55*phase(7.5,9.25),-.57)+V(.018,.023,-.33)*(.63+.37*phase(7.25,8.34));target=cell-X*shakeOffset*.12+Y*(.055*(1-phase(7.25,8.34)));fov=.93;}
 else{eye=cell+V(-.036,.041,.323);target=cell;fov=.84;}
}
