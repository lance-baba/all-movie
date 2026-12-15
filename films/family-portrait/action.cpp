const M silk(0xb42339,SATIN),spruce(0x215257,WOOL);
void ears(int who,V p,float up){
 M cloth=who==1?spruce:silk;
 V elbow=V(who==1?.31:.11,1.36,-.21);
 form({{who==1?.155f:.18f,1.44,-.04},elbow,p-Y*.077},{.059,.047,.035},cloth,X,.94,24,24,.003);
 pipe(p-Y*.084,p-Y*.056,.035,who==1?ivory:gilt,32,.031);
 form({p-Y*.06,p-Y*.023,p,p+Y*.022},{.028,.041,.04,.017},flesh,X,.58);
 for(int s:{1,-1}){
  V a=p+X*(s*.013)+Y*.012;
  V b=a+V(s*.022+(who==1?.022:-.021),.047,0),c=b+V(s*.017+(who==1?.021:-.021),.043,-.005);
  form({a,b,c,c+Y*.008},{.012,.010,.009,.001},flesh);
  oval(p+V(s*.027,.01,.018),{.013,.021,.013},flesh,24);
 }
 form({p+V(.029,-.03,.004),p+V(.016,-.008,.03),p+V(-.016,-.005,.032)},{.017,.015,.006},flesh,Y);
}
float wrist(){return span(5.23,6.74,13.98,15.51);}
void family(){
 for(int id=0;id<3;id++){
  bool dad=id==1,mom=id==2;
  float u=wrist(),close=span(5.85,7.9,14,14.9);
  float dx=(id-1)*(.352+.009*close);
  Frame save=place({dx,(mom?-.071:dad?-.028:0)+.005*sin(t*3+id),dad?.23:.108});
  auto q=pose({0,1.20,0},(1-id)*.35,.09*close,(id-1)*(.065+.006*close));
  place(-Y*1.20);
  M cloth=dad?spruce:mom?silk:suit;
  if(!id){garment();trousers();}else{
   form({Y*.61,Y*.95,Y*1.2,Y*1.391,Y*1.445,Y*1.501,Y*1.527},{.175,.19,.163,.211,.21,.146,.052},cloth,X,.69,54,64,.002);
   pipe(Y*1.49+Z*.046,Y*1.651+Z*.046,.056,flesh,32);
   pipe(Y*1.49+Z*.046,Y*1.535+Z*.046,.074,ivory,40,.065);
   if(dad){
    for(int s:{-1,1})tri({s*.067,1.531,.085},{s*.081,1.439,.151},{0,1.498,.15},ivory);
    for(int k=0;k<3;k++)oval({0,1.418-.068*k,.144-.011*k},{.007,.007,.005},gilt);
   }else{
    for(int i=-11;i<=11;i++)oval({.009*i,1.337+.00076*i*i,.149-.00014*i*i},{.006,.006,.006},ivory,16);
    rose({.115,1.439,.126},.62,ivory);
   }
  }
  for(int s:{1,-1}){
   if(id==0&&s==1){
    V end=mix(V(.205,.86,.09),V(.145,1.308,.367),u);
    V elbow=mix(V(.214,1.147,.09),V(.015,1.159,.267),u);
    sleeve({.176,1.431,.011},elbow,end);
    V dir=(end-elbow).unit();
    supportedHand(end,end+dir*.067,dir,(Z.cross(dir)).unit());
    pipe(end-dir*.051,end-dir*.024,.045,iron,30);
    box(end-dir*.032+Z*.042,{.046,.035,.013},0x18181b);
   }else{
    if((mom&&s==-1)||(dad&&s==1)){
     float f=dad?ramp(17.89,19.12):span(7.95,9,14.05,14.85);
     if(f>.001){
      V aim=dad?V(.185,1.819,-.119):V(-.283+.079*(-lean(t-.31)/.24),1.899,-.067);
      F=q;ears(id,mix(V(dad?.23:-.16,1.11,-.24),aim,f),f);
      pose({0,1.20,0},(1-id)*.35,.09*close,(id-1)*(.065+.006*close));place(-Y*1.2);continue;
     }
    }
    form({{s*.147,1.472,0},{s*.191,1.399,0},{s*.202,1.16,.023},{s*.189,.64,.137}},{.034,.064,.057,.04},cloth,X,1,28,44,.003);
   }
  }
  player(id);F=save;
 }
}
V wc;
void macro(){
 wc=V(.002*sin(t*3),1.37+.001*sin(t*5),.57);
 auto old=place(wc);
 M band(0x27383b,WOOL);
 pipe({-.13,0,-.044},{.13,0,-.044},.034,flesh,54,.035);
 pipe({-.017,0,-.044},{.017,0,-.044},.039,band,64);
 for(int s:{1,-1})for(float y=-.035;y<.036;y+=.0022){
 float z=-.044+sqrtf(.038*.038-y*y);
 pipe({-.016,y,z},{.016,y,z},.0005,iron);
 }
 pipe({.021,0,-.006},{.027,0,-.006},.004,chrome,32);
 for(float depth:{-.004f,-.001f,0.f}){
 float w=.022-depth*.25,h=.026-depth*.25;
 auto mat=depth==0?M(0x080e15):depth<-.002?chrome:iron;
 for(int i=-100;i<=100;i++){
  float y=i*h/100,ex=max(0.f,abs(y)-(h-.007f)),x=w-.007+sqrtf(max(0.f,.000049f-ex*ex));
  box({0,y,depth-.003},{2*x,.00054,.006},mat);
 }
 }
 panel({0,.004,.0003},X*.041,Y*.035,M(0x222222,49));
 ring({0,-.019,.0006},X,Y,.0042,.00037,M(0xffffff,LIGHT));
 pipe({0,-.019,.0003},{0,-.019,.0005},.00338,M(0xffffff,LIGHT),40);
 float u=ramp(11.54,12.395);
 V tip((1-u)*.039,-.019-(1-u)*.044,.0089+.033*(1-u));
 form({tip-X*.006,tip,tip+V(.018,-.016,.007),tip+V(.054,-.055,.016)},{.001,.008,.009,.011},flesh,X,.95,28,36);
 oval(tip+V(.003,-.004,.008),{.005,.006,.001},0xe29d8c,28);
 F=old;eye={0,1.378,.79};target=wc*.72+V(0,1.37,.57)*.28;fov=.51-.04*ramp(7.5,9);
}
