// Metrical, time-normalized dolly with independently tracked aim and focal plane.
struct Rig {
 V origin,f,r,b;
 float h,aperture,focus,gain;
};
struct Mark {V pos,aim; float angle;};
struct Dolly {
 Mark start,stop;
 V offset;
 float aperture,focus0,focus1;
 float ease;
 Rig at(float t){
  float u=mix(t,smooth(t),ease);
  V o=mix(start.pos,stop.pos,u)+offset*(4*u*(1-u));
  V aim=mix(start.aim,stop.aim,u);
  V f=(aim-o).unit(),r=f.cross(Y).unit();
  float focus=mix(focus0,focus1,u);
  return {o,f,r,r.cross(f),tanf(mix(start.angle,stop.angle,u)*PI/360),aperture,
    focus>0?focus:(aim-o).len(),exposure};
 }
};
Rig photograph(int shot,float u){
 switch(shot){
 case 0:
  frame(1);
  return Dolly{{{-2.16,1.21,6.52},{-3.71,2.48,-3.8},84},
    {{-.72,1.66,.62},{1.85,1.72,-10.8},74},{.164,-.051,0},0,0,0,.45}.at(u);
 case 1:
  frame(1);
  return Dolly{{{-1.415,.264,3.898},{-.992,.012,2.78},45},
    {{-1.293,.249,3.834},{-.951,.016,2.764},40},{},.001,1.5,1.2,.7}.at(u);
 case 2:
  frame(3);
  return Dolly{{{1.392,-.071,6.84},{.684,-.556,-1.4},68},
    {{1.652,-.153,3.14},{1.065,-.212,-5.15},62},{.045,0,0},.0053,3.43,5.4,.27}.at(u);
 case 3:
  frame(2);
  return Dolly{{{-5.688,1.367,.188},{-4.88,1.147,-.294},56},
    {{-5.394,1.267,-.021},{-4.932,1.07,-.312},49},{-.012,0,0},.0049,0,0,.56}.at(u);
 case 4:
  frame(1);
  return Dolly{{{-2.652,1.57,3.15},{-1.631,1.853,-4.83},73},
    {{-.694,1.501,2.442},{1.08,1.388,-6.33},65},{0,.043,-.05},.0027,5,10,.48}.at(u);
 case 5:
  frame(3);
  return Dolly{{{1.16,.784,-4.35},{3.39,.879,-19},35},
    {{1.41,.779,-5.68},{3.485,.557,-23.3},25},{},.003,16,21,.53}.at(u);
 default:
  frame(1);
  return Dolly{{{-1.421,2.24,3.173},{-1.956,2.77,1.79},59},
    {{-1.513,2.31,3.13},{-1.981,2.772,1.791},58},{},.0087,0,0,.81}.at(u);
 }
}
