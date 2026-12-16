// Coordinates relative to the apartment floor, in metres.
const M cord(0xe13218), knit(0xb02436,WOOL), sea(0x136873,SATIN), postal(0x143452,WOOL), kraft(0xc18a53), tape(0xd9a05c,SATIN);
void actor(int id){
 bool dad=id==1,mom=id==2,post=id==3;
 M cloth=dad?M(0x255854,WOOL):mom?knit:post?postal:M(0x39577a,WOOL);
 form({Y*.838,Y*.95,Y*1.2,Y*1.391,Y*1.445,Y*1.501,Y*1.527},{.175,.19,.163,.211,.21,.146,.052},cloth,X,.69,54,64,.002);
 pipe(Y*1.49+Z*.046,Y*1.651+Z*.046,.056,flesh,32);
 pipe(Y*1.482+Z*.046,Y*1.535+Z*.046,.074,post?M(0xffae18):ivory,40,.065);
 if(dad||post){
  for(int s:{-1,1})tri({s*.067,1.531,.085},{s*.081,1.439,.151},{0,1.498,.15},ivory);
  for(int k=0;k<3;k++)oval({0,1.418-.068*k,.144-.011*k},{.007,.007,.005},gilt);
 }
 if(mom)for(int i=-11;i<=11;i++)oval({.009*i,1.374+.00076*i*i,.151-.00014*i*i},{.006,.006,.006},ivory,16);
 if(!id)for(int s:{1,-1}){
  stroke3({s*.066,1.507,.094},{s*.19,1.468,.121},{s*.03,1.43,.157},.023,lapel,.036);
  pipe({s*.052,1.447,.161},{s*.048,1.304,.15},.0034,ivory);
 }
 if(post){
  box({0,1.39,.147},{.31,.03,.004},0xffae18);
  box({.103,1.354,.15},{.084,.057,.006},cream);
  box({.1,1.363,.154},{.056,.012,.002},postal);
  box({.1,1.344,.154},{.04,.006,.002},postal);
 }
 player(id);
}
