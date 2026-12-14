// Backlit occupant. The two wider camera angles can see into the cabin.
void occupant(){
 M wool(0x252932,RUB),skinTone(0xb98665,LEATHER),hair(0x211a18,RUB);
 V neck(-.389,1.057,-2.235);
 oval(neck-Y*.157-Z*.043,{.202,.263,.103},wool,23);
 pipe(neck-Y*.081,neck+Y*.045,.053,skinTone,18);
 V head=neck+Y*.109+Z*.037;
 oval(head,{.089,.122,.099},skinTone,32);
 oval(head+Y*.036-Z*.014,{.095,.106,.105},hair,34);
 oval(head-Y*.042+Z*.026,{.074,.072,.076},skinTone,26);
 oval(head+Z*.092-Y*.009,{.017,.029,.023},skinTone,12);
 for(int s:{1,-1}){
  oval(head+X*(s*.086)-Y*.006,{.012,.023,.018},skinTone,18);
  oval(head+V(s*.034,.004,.089),{.025,.005,.005},hair,14);
  oval(head+V(s*.072,.015,-.026),{.024,.056,.055},hair,18);
  V shoulder=neck+V(s*.163,-.086,-.045),elbow=neck+V(s*.207,-.243,.126);
  V hand(-.389+s*.181,1.021,-1.963);
  oval(shoulder,{.076,.076,.078},wool,18);
  pipe(shoulder,elbow,.071,wool,22,.054);
  pipe(elbow,hand,.054,wool,20,.038);
  oval(hand,{.034,.048,.038},skinTone,16);
 }
}
