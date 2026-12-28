namespace life {
// Weighted dispenser with a cardboard core, tape bridge and a toothed lip.
void dispenser(V p){
 Frame f=pose(p,.04,0);
 soft({0,.009,0},{.216,.018,.078},.007,rubber);
 soft({0,.022,0},{.211,.021,.076},.008,red);
 for(int s:{-1,1}){
  beam({-.067,.027,.033*s},{-.044,.069,.033*s},.012,.029,red);
  pipe({-.044,.068,s*.025},{-.044,.068,s*.039},.018,red,20);
  pipe({-.044,.068,s*.038},{-.044,.068,s*.041},.011,chrome,20);
 }
 pipe({-.044,.068,-.033},{-.044,.068,.033},.016,ink,32);
 for(int i=0;i<64;i++){
  auto strip=[&](float r,float z,float n){float t=n*TAU/64;return V(-.044+r*cos(t),.068+r*sin(t),z);};
  for(int side:{-1,1})grid([&](float u,float v){return strip(.018+.03*v,side*.024,i+u);},gold,1,1);
  grid([&](float u,float v){return strip(.048,.048*(v-.5),i+u);},wheat,1,1);
  grid([&](float u,float v){return strip(.018,.048*(v-.5),i+u);},paper,1,1);
 }
 soft({.084,.051,0},{.033,.068,.069},.006,ink);
 box({.085,.086,0},{.021,.004,.057},chrome);
 panel({.025,.101,0},V(.117,-.028,0),Z*.048,wheat);
 for(int j=-7;j<=7;j++)tri({.096,.084,j*.0038-.0019},{.096,.084,j*.0038+.0019},{.097,.09,j*.0038},chrome);
 F=f;
}
void packing(){
 Frame f=pose({-1.87,0,-.017},.214,0);
 dispenser({-.242,.986,.313});
 // Job slip, clipped to the top of the existing order pad, under the pen.
 V p(-.044,1.0103,.102);
 panel(p,X*.204,Z*.137,cream);
 box(p-Z*.067+Y*.002,{.076,.005,.009},chrome);
 for(int i=0;i<5;i++){
  V a=p+Z*(-.048+i*.023);
  panel(a-X*.084+Y*.0002,X*.012,Z*.012,mint);
  if(i>=3)panel(a-X*.084+Y*.0003,X*.009,Z*.009,paper);
  panel(a-X*.013+Y*.0003,X*(.074+.039*(i%2)),Z*.002,navy);
  panel(a+X*.071+Y*.0003,X*.03,Z*.003,cork);
 }
 for(int n=0;n<7;n++)soft({.342,.991+.01*n,.295},{.259,.01,.146},.004,n%2?wheat:birch);
 box({.341,1.058,.295},{.021,.004,.148},linen);
 for(int s:{-1,1})box({.341,1.022,.295+.074*s},{.021,.072,.003},linen);
 mug({-.159,.986,-.095},mint,1.16);
 for(int i:{-1,1}){
  V a(-.164+.025*i,1.194,-.095);
  pipe({-.164-.011*i,1.079,-.095},a-Y*.023,.005,chrome);
  ring(a,X,Y,.022,.006,red,24);
 }
 for(int j=0;j<4;j++)pipe({-.155+.009*j,1.068,-.068},{-.168+.02*j,1.132+.031*(j%3),-.049},.006,j%2?gold:ink,10);
 for(int j=0;j<3;j++){
  V a(.018,.986+.043*j,-.125);
  pipe(a,a+Y*.043,.061,paper,36);
  pipe(a+Y*.043,a+Y*.044,.024,cork,28);
  pipe(a+Y*.044,a+Y*.0445,.021,ink,28);
 }
 F=f;
 // A pinboard plus the packaging bin in the gap left of the parcel racks.
 box({-2.648,1.754,-1.863},{.671,.956,.051},walnut);
 box({-2.648,1.754,-1.835},{.625,.904,.012},cork);
 pinned({-2.78,1.969,-1.823},.234,.326,.102,paper,1);
 pinned({-2.521,1.891,-1.821},.219,.299,-.06,linen,0);
 pinned({-2.68,1.543,-1.821},.277,.186,-.094,ivory,3);
 soft({-2.677,.408,-1.456},{.466,.816,.405},.02,navy);
 panel({-2.677,.8165,-1.456},X*.438,Z*.372,ink);
 for(int i=0;i<6;i++){
  V p(-2.808+.132*(i%3),.797,-1.553+.181*(i/3));
  V q=p+Y*(.358-.045*(i%4));
  pipe(p,q,.059,i%2?paper:wheat,28);pipe(q,q+Y*.0007,.049,walnut,28);
 }
}
void basket(V p,float a,float s){
 Frame f=pose(p,a,0);place({},X*s,Y*s,Z*s);
 auto weave=[](float u,float v,float b){
  return V((.224+.052*v+b)*cos(u),v*.245,(.134+.042*v+b)*sin(u));
 };
 grid([&](float u,float v){return weave(u*TAU,v,-.005);},leather,64,5);
 for(int j=0;j<40;j++)pipe(weave(j*TAU/40,0,0),weave(j*TAU/40,1,0),.006,birch,6);
 for(int j=0;j<17;j++)grid([&](float u,float v){
  return weave(u*TAU,(j+.92*v)/17,.006*cos(u*TAU*20+j*PI));
 },j%2?cork:birch,160,2);
 for(int j=0;j<80;j++)pipe(weave(j*TAU/80,1,0),weave((j+1)*TAU/80,1,0),.011,leather);
 for(int side:{-1,1})for(int k=0;k<32;k++){
  auto arch=[&](int i){float t=PI*i/32;return V(.207*cos(t),.219+.238*sin(t),side*(.112-.047*sin(t)));};
  pipe(arch(k),arch(k+1),.012,leather,10);
 }
 pipe({},Y*.073,.135,walnut,36);box({0,.038,0},{.335,.07,.166},walnut);
 for(int j=0;j<3;j++)for(int i=0;i<4-j;i++)for(int k=0;k<3-j;k++)
  street::fruit({(i-1.5+.5*j)*.08,.112+j*.0566,(k-1+.5*j)*.08},0,.0402,true);
 F=f;
}
void market(){
 // Open sign suspended from the frame with a separate hook at each corner.
 V p(1.436,1.74,-1.377);
 box(p,{.568,.238,.032},birch);
 panel(p+Z*.017,X*.537,Y*.205,red);tag(61,p+Z*.018,.449,.177,ivory);
 for(int s:{-1,1})pipe(p+V(.215*s,.105,0),p+V(.215*s,.711,-.096),.005,iron);
 for(int s:{-1,1})herb({s*2.413,.973,-1.413},.153,s<0?coral:ink);
 Frame stall=pose({-1.705,0,.212},.243,0);
 basket({-.454,0,.902},-.079,.951);
 // Folded paper bags in a shallow slatted wall rack at the end of the stand.
 box({-.894,.521,.184},{.254,.031,.371},oak);
 for(int t:{-1,1})box({-1.012,.602,.184+.148*t},{.018,.166,.023},oak);
 for(int j=0;j<9;j++){
  float x=-.792-.024*j;
  float h=.288+.022*(j%3);
  box({x,.5365+h*.5,.184},{.021,h,.286},wheat.scale(1-.054*(j%4)));
  box({x-.011,.579,.184},{.002,.081,.283},birch);
 }
 for(int j=0;j<2;j++){
  for(int t:{-1,1})box({-.894,.588+.072*j,.184+.169*t},{.254,.054,.016},birch);
  box({-1.013,.588+.072*j,.184},{.016,.054,.339},oak);
 }
 F=stall;
 basket({2.624,0,.761},-.416,.846);
}
}
