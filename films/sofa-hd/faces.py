from pathlib import Path
import os
s=Path('portrait.h').read_text().replace('int who=mom?1:0;','int who=role;')
s=s.replace('float smile=actor.smirk;', 'float smile=actor.smirk;').replace('float pitch=actor.down+.077*nod-.33*actor.lean;', 'float pitch=actor.down+.068*nod-.53*actor.lean;')
s=s.replace('if(mom){\n  // Shoulder', '''if(who==2) {
  // A dark tied bun with a saffron scarf, short side curls and thin circular glasses.
  M brown(0x261d26),rim(0x442334), ochre(0xb97321);
  oval({0,.058,-.042},{.107,.116,.103},brown,48);
  oval({0,.042,-.078},{.099,.124,.063},brown,44);
  oval({.021,.151,-.086},{.07,.064,.067},brown,42);
  ring({.02,.121,-.073},X,Z,.062,.009,ochre,36);
  for(int side:{-1,1}){
   for(int j=0;j<17;j++){
    float q=j/16.f;
    V root(-.025,.147,.001);
    V mid(side*(.064+.032*q),.124,.112-.121*q);
    V tip(side*(.082+.012*q),.029-.046*q,.056-.114*q);
    lockOfHair(root,mid,tip,.021,j%3?0x2d2125:0x433039);
   }
   for(int j=0;j<9;j++){
    float q=j/8.f;
    lockOfHair({-.027,.149,.025},{.026f*side,.119,.115},{(.082f-.04f*q)*side,.022f+.049f*q,.064f+.035f*q},.021,j%3?0x352129:0x493239);
   }
   V c(.037*side,.0004,.103);
   ring(c,X,Y,.030,.00185,rim,42);
   pipe(c+X*(.03*side),V(.089*side,.009,.012),.0016,rim,8);
   oval({.084*side,-.037,.021},{.006,.008,.005},ochre,16);
   oval({.084*side,-.049,.021},{.005,.007,.005},ivory,14);
   lockOfHair({side*.072,.089,.026},{side*.108,.028,.028},{side*.08,-.047,.042},.012,0x3d2522);
  }
  stroke3({-.009,.002,.103},{0,.009,.105},{.009,.002,.103},.0017,rim,.0017,9);
  F=save;return;
 }
 if(mom){
  // Shoulder''')
Path(os.environ['B'],'faces.h').write_text(s)
