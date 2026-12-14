  if(street){
   // Crossfall, tyre paths, drainage and coarse aggregate exposed at the crown.
   float x=abs(p.x);
   float trough=expf(-sq((abs(x-1.66f)-.84f)/.213f));
   float gutter=remap(2.96,3.57,x);
   float water=level+.037*(b-.5)+.044*(m-.5)+.052*trough+.13*gutter+.051*noise(p*V(3.82,1,1.46));
   depth=remap(.506,.648,water);
   if(depth<.05){
    k=ASPHALT;
    c=V(.014,.017,.018)*(.41+.58*g+.34*b);
    n=(n+jitter*.24).unit();
    return;
   }
   // Break up reflected lamp edges in the shallows.
   n=(n+jitter*(.048f*sq(1-depth)+.004f)).unit();
  }
