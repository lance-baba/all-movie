namespace suv {
V outer(float u,float y,float extra=0){float x=u*(w(y)-.0055f);return {x,y,zface(x,y)+extra};}
V lifted(V p,float theta){
 V d=p-hinge;
 return hinge+X*d.x+Y*(d.y*cosf(theta)+d.z*sinf(theta))+Z*(d.z*cosf(theta)-d.y*sinf(theta));
}
void hatch(float th){
 // Body-mounted return, D-seal and hydraulic lift struts.
 for(int s:{-1,1}){
   grid([&](float u,float v){float y=.662+.976*v;return V((w(y)-.053*u)*s,y,zface(w(y),y)-.048*u);},plastic,8,156);
   trace([&](float v){float y=.681+.934*v;return V(s*(w(y)-.051),y,zface(w(y),y)-.046);},.0128,black,107,12);
   trace([&](float v){float y=.669+.965*v;return V(s*w(y),y,zface(w(y),y));},.006,edge,100);
   grid([&](float u,float v){V p=corner(s,1.637,v);V a=V(s*(1-v)*.774,1.68,.225-.014*v);return mix(p,a,u);},body,5,41);
   auto mount=V(.647*s,.966,.552);
   V end=lifted({s*.61,1.373,.389},th);
   V d=(end-mount).unit();
   oval(end,.017,black,24);oval(mount,.017,black,24);
   pipe(mount,mount+X*(.089*s),.012,silver,16);
   pipe(mount,mount+d*.412,.0148,plastic,18);
   pipe(mount+d*.393,mount+d*.412,.0167,black,18);
   pipe(mount+d*.412,end,.007,silver,16);
   pipe(end,lifted({s*.631,1.478,.334},th),.009,iron,16);
   soft({s*.416,1.623,.201},{.111,.071,.123},.012,iron);
 }
 soft({0,1.635,.144},{1.31,.079,.223},.028,body);
 soft({0,1.586,.138},{1.241,.042,.188},.017,lining);
 pipe({-.552,1.59,.23},{.552,1.59,.23},.014,edge,16);
 // Single hinge transform carries glass, outer skin, inner trim, wiper, stop lamp and pull.
 float c=cosf(th),sine=sinf(th);
 V v={0,c,-sine},b={0,sine,c};
 auto f=place(hinge-v*hinge.y-b*hinge.z,X,v,b);
 auto band=[&](float lo,float hi,float dz,M mat){
  grid([&](float u,float v){return outer(u*2-1,mix(lo,hi,v),dz);},mat,133,19);};
 band(.684,.949,0,body);band(.949,1.123,0,onyx);band(1.123,1.173,0,body);
 band(.684,1.173,-.059,plastic);
 band(1.173,1.603,0,tint);
 band(1.603,1.659,0,onyx);
 band(1.603,1.659,-.038,black);
 for(int s:{-1,1}){
  for(auto e:vector<pair<float,float>>{{.684,1.173},{1.173,1.603},{1.603,1.659}}){
   grid([&](float u,float v){return outer(s,mix(e.first,e.second,v),-u*(e.first<1.17?.059:.038));},rubber,4,93);
  }
  grid([&](float u,float v){return outer(s*(.927+.073*u),1.173+.43*v,.003);},onyx,5,34);
  trace([&](float t){return outer(s*.94,1.173+.43*t,-.016);},.025,plastic,76,12);
  // Reflector cells taper inward from the fixed lamp.
  for(int j=0;j<2;j++){
   float y=j?1.07:.991;
   grid([&](float u,float v){return outer(s*(.24+.76*u),y+(.5-v)*(.009+.035*u)+.028*(1-u),.009);},crimson,84,8);
   trace([&](float t){return outer(s*(.32+.68*t),y+.025*(1-t),.012);},.0067,red,68);
  }
  // Lower edge seam and glass heating wires
  grid([&](float u,float v){return outer(s*u,.684,-.059*v);},edge,50,1);
  pipe({s*.41,1.65,.208},{s*.41,1.565,.251},.019,black,20);
 }
 for(float y:{1.177f,1.608f})trace([&](float t){return outer(2*t-1,y,-.019);},.021,edge,96);
 for(int i=0;i<10;i++)trace([&](float t){return outer(t*1.84-.92,1.213+i*.041,.001);},.00054,M(0x583c27),60,4);
 trace([&](float t){return outer(t*2-1,1.035,.004);},.005,crimson);
 soft({0,1.024,.701},{.19,.111,.051},.017,onyx);
 soft({0,.842,.704},{.546,.181,.027},.013,onyx);
 soft({0,.842,.721},{.436,.138,.016},.007,M(0x2a4961,METAL));
 for(int a:{-1,1}){
   for(int b:{-1,1})pipe({a*.192,.842+.055*b,.728},{a*.192,.842+.055*b,.735},.0057,silver,16);
   soft({a*.11,.936,.717},{.065,.009,.022},.003,iv);
 }
 // Privacy blank, with a fine top lip, a camera and a recessed grip
 soft({0,.945,.713},{.471,.025,.064},.009,body);
 pipe({0,.934,.736},{0,.927,.751},.011,black,20);
 trace([&](float t){return outer(t*2-1,.721,.002);},.005,chrome,68);
 V pivot=outer(.02,1.205,.024);
 pipe(pivot-Z*.041,pivot,.017,black,24);
 trace([&](float t){return outer(.02-.55*t,1.207+.037*t,.026);},.009,black,29);
 trace([&](float t){return outer(-.19-.634*t,1.243,.013);},.0078,edge,52);
 soft({0,1.653,.332},{1.252,.045,.185},.026,body,9);
 soft({0,1.628,.358},{1.244,.023,.153},.011,onyx);
 soft({0,1.647,.426},{.687,.018,.006},.003,crimson);
 // Internal handhold and lock, seen from the back seat
 soft({0,.781,.598},{1.01,.16,.066},.029,plastic);
 soft({0,.712,.574},{.123,.056,.039},.013,black);
 soft({.289,.77,.566},{.168,.065,.035},.013,black);
 soft({.289,.753,.544},{.172,.022,.022},.009,lining);
 soft({-.349,.762,.561},{.05,.031,.01},.004,black);
 F=f;
}
}
