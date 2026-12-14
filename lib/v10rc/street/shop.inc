 // Retain structural bays. Owners installed different fascias over time.
 float era=hash2(j+97,s+2),trade=hash2(j+47,s+41);
 float fascia=.424+.52*era,wBoard=3.23+1.71*trade;
 float height=3.12+.29*trade,offset=(era-.5)*(4.88-wBoard);
 V center(offset,height,.445);
 box({0,3.29,.121},{5.08,1.03,.227},painted);
 box(center-Z*.132,{wBoard+.054f,fascia+.057f,.271},iron);
 bool open=(j+s+5)%3!=0;
 V stock=mix(c,V(2.91,2.44,1.64),.33f);
 box(center+Z*.017,{wBoard,fascia,.036},M(stock*(open?.07+.16*trade:.009),LIGHT));
 int ids[]={30,32,34,39,45,47,51,38};
 label(ids[(j+18+s)%8],center+Z*.038,wBoard*R(.58,.82),fascia*.71,coal);
 for(int edge:{-1,1}){
  box(center+Y*(edge*fascia*.5)+Z*.034,{wBoard,.018,.026},metal);
  pipe(center+X*(edge*wBoard*.44)-Z*.21,center+X*(edge*wBoard*.44)-Z*.115,.026,iron);
 }
