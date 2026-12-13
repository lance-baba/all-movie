void sleeve(V shoulder,V elbow,V wrist){
 V dir=(wrist-elbow).unit();
 // Sleeve rolls around the inside elbow, finishing just shy of the shirt cuff.
 form({shoulder+Y*.026,shoulder, mix(shoulder,elbow,.61f),elbow-dir*.005,
       mix(elbow,wrist,.28f)-Y*.008, wrist-dir*.089,wrist-dir*.03},
      {.031,.065,.061,.059,.054,.048,.041},suit,X,.99,42,76,.0054);
 oval(shoulder-Y*.009,{.067,.063,.071},suit,38);
 pipe(wrist-dir*.043,wrist-dir*.009,.038,ivory,38,.037);
 for(int i=0;i<3;i++){
  V p=wrist-dir*(.05+.016*i)+Y*.048;
  pipe(p,p+Y*.004,.0053,iron,16);
 }
 pipe(wrist-dir*.018,wrist+dir*.017,.031,skin,30,.027);
}
void supportedHand(V wrist,V root,V axis,V up){
 V normal=Z;
 V q=root+up*.01;
 form({wrist,mix(wrist,q,.66f),root+axis*.003,root+axis*.017,root+axis*.024},{.026,.044,.042,.036,.013},skin,up,.44,25,20);
 for(int i=0;i<4;i++){
  float offset=(1.55-i)*.019;
  V a=root+up*offset+normal*(.011-.005*abs(i-1));
  float size=1-.076*abs(i-1)-.10*(i==3);
  V b=a+axis*(.038*size)+up*(.006+i*.001)+normal*.003;
  V c=b+axis*(.024*size)+up*.006-normal*.004;
  V end=c+axis*(.016*size)-normal*.013;
  form({a-axis*.023-normal*.01,a,b,c,end,mix(end,c,-.30f)},{.012,.0105,.0094,.008,.007,.001},skin,up,.89,18,20);
  V n=(end-c).unit();
  Frame old=place(mix(c,end,.81f)+(normal+Z)*.0043,n,up,Z);
  oval({},{.006,.0048,.0018},0xe7b69e,16);F=old;
  if(i==2 && axis.x<0)ring(mix(a,b,.45f),up,normal,.0106,.0022,gilt,32);
 }
 V a=mix(wrist,root,.62)+up*.028;
 form({a,a+up*.021+axis*.024,a+up*.027+axis*.055,a+up*.041+axis*.069-Z*.014},
      {.018,.015,.012,.002},skin,up,.89,18,22);
}
void cradle(){
 V left(-.137,1.218,.302),right(.116,1.163,.334);
 sleeve({-.203,1.398,0},{-.23,1.104,.065},left);
 sleeve({.205,1.394,.0},{.239,1.072,.066},right);
 supportedHand(left,{-.084,1.213,.335},V(.982,.19,0),V(-.19,.982,0));
 supportedHand(right,{.064,1.182,.356},V(-.939,.342,0),V(.342,.939,0));
}
