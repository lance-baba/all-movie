void camera(){
 float u=ramp(8.15,8.97),v=ramp(10.23,10.92);
 target=base+V(.062+.202*u-.09*v,.092+.044*u+.113*v,.02);
 eye=target+V(0,.265-.14*v,.72);
 fov=1.28-.308*u+.09*v;exposure=.91;
}
