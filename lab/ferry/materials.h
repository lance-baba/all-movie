constexpr int SEA=23, CLIFF=24, WET=25, IRONPLATE=26, GRANITE=27;
M creamcoat(0xded7be,IRONPLATE),green(0x1d4a49,IRONPLATE),red(0xb1381a,IRONPLATE),ink(0x202928,IRONPLATE),golden(0xe9ae38,IRONPLATE);
M warm(V(12,5.2,1.2),LIGHT), coolWhite(V(5,8,9),LIGHT),alarmRed(V(16,.36,.06),LIGHT);
M waterMat(0x132e36,SEA),grainy(0x52595c,GRANITE);
void fixture(V p,V intensity,float radius=.19){
 pipe(p+Y*radius,p,radius*.46,ink,20,radius);
 oval(p-Y*(radius*.14),{radius*.83,radius*.34,radius*.83},M(intensity,LIGHT),20);
 lamp(p-Y*radius*.58,intensity,-Y,-.19,radius*.77);
}
