float hold(float a,float b,float c,float d){return S(a,b)-S(c,d);}
float reaction(){
 return beat(8,.43)+beat(23,.32)+beat(36.7,.41)+beat(101.3,.26)+beat(125.1,.27)+beat(156,.38)+beat(230,.46)+beat(253.2,.33)+beat(273,.42)+beat(280,.46)+beat(331,.45)+beat(393,.44)+beat(444,.53)+beat(481.9,.53)+beat(537,.39);
}
float showTable(){
 return span(-2,12,1.7)+span(39,65,2.2)+span(80,89,2)+span(96,132,2.4)+span(138,145,1.9)+span(159,165,2)+span(170,211,2.5)+span(219,240,2)+span(262,269,2)+span(287,300,2.5)+span(309,324,2)+span(346,396,2.2)+span(407,437,2.5)+span(497,506,2.1)+span(518,524,2.1);
}
float checkPartner(){
 return sat((1-sat(showTable()))*(.84+.16*pulse(3.91,1))+.79*reaction()+.34*sat(pulse(6.38,2.2)));
}
float inspectJar(int j){
 return j==0?hold(81,82,87,88)+hold(286.8,289.6,299.7,301.4):
 j==1?hold(3,4.15,9,10.6)+hold(59.4,60.55,63.6,65)+hold(319.3,320.5,323.1,324.8)+hold(436.6,438,440.3,441.7):
 hold(423,424,426,427.4);
}
float up(int j){
 return j==0?hold(127.2,128.55,132,133.5)+hold(172.8,174,176.2,177.5)+hold(184.5,185.3,185.7,186.65):
 j==1?hold(313.5,314.55,316,317.55)+hold(344.8,345.9,346.8,347.85):0;
}
float openLid(int j){
 return j==0?hold(128.65,131.95,173.9,176.15):j==1?hold(314.4,316,345.85,346.84):0;
}
V jar(int j){
 V p(j==0?-.151:j==1?.024:.203,.002,j==1?.089:.048);
 if(!j)p=p+V(.054,0,.017)*hold(81.7,83,240.8,242.3)+V(.014,.158,-.035)*hold(287,289.2,299.7,301.4);
 if(j==1)p=p+V(-.018,0,-.082)*hold(79.1,80.8,243,244.6);
 return p+Y*(inspectJar(j)*.116);
}
V cover(int j){
 return jar(j)+Y*.129+Y*(up(j)*.105)+((j==0?V(-.159,-.108,.053):V(.15,-.108,.112))*openLid(j));
}
float raised(){return hold(192,193.5,205,206.44)+hold(227,228.2,231,232.5)+hold(349.2,350.45,352.1,353.4)+hold(369,370,382.6,384.15)+hold(395.9,397.2,399.7,401);}
V pump(){
 V dock(.368,.046,.052),mid=cover(1)+Y*.061,left=cover(0)+Y*.061;
 float p=hold(194,204.8,228.18,231.15),q=hold(350.25,352,397.35,399.6);
 V pos=mix(mix(dock,left,p),mid,q);
 return pos+Y*(raised()*.158)+V(.012,.068,-.056)*hold(370,371,381,382.7);
}
float run(){return hold(210,210.17,223.6,223.8)+hold(355.45,355.7,367.85,368.15)+hold(385.2,385.4,392.05,392.3);}
float twist(){
 float f=0;for(float x:strokes)f+=hold(x-.27,x+.08,x+.11,x+.41);return f;
}
float chipLift(){return hold(141.1,142.7,154.15,154.7);}
V chipPoint(){return mix(mix(jar(0)+Y*.108,V(.045,.292,.069),ease(141.1,142.8)),V(.173,.57,-.102),ease(151.6,154.1));}
