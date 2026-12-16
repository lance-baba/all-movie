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
