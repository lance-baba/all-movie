import {colors} from './world.js'
export function rail(k){
 const {cream,red,blue,iron,dark,gold,rust,white,wood}=colors
 const {rnd,pi,add,box,bar,soft,pipe,link,cable,sign,plate,ivy,props,cabinet,extinguisher,debris,caution}=k
 sign('station','西 河 站','X I H E    /    1 9 3 2')
 sign('num','02','PLATFORM','#183140')
 sign('exit','出口 ↗','SOUTH   /   WAY OUT','#194432')
 sign('tickets','售 票 处','INFORMATION   &   FARES','#482716')
 sign('poster','ALPINE','S U M M E R    1 9 7 6','#9c4326')
 sign('board','18  :  45','LAST   TRAIN    /    DELAYED','#151b1b','#f2ab53')
 box('floor',0x978d78,3.22,-.183,0,9.56,.366,38)
 box('stone',dark,-1.57,-.303,0,.16,.6,38)
 box('stone',0x6f665c,-4.82,-.71,0,6.38,.22,38)
 for(let x of [-5.1,-3.63]){
  bar(rust,x,-.455,0,.097,.191,38);bar(iron,x,-.353,0,.146,.032,38)
 }
 for(let z=-18.7;z<=19;z+=.68){
  box('timber',0x604231,-4.36,-.567,z,2.59,.091,.232)
  for(let x of [-5.26,-4.95,-3.78,-3.48])pipe(rust,x,-.491,z,.044,.054,'y','metal','hex')
 }
 for(let i=0;i<640;i++)add('rock','stone',rnd()<.5?iron:cream,-7.8+rnd()*5.89,-.61,18.8-rnd()*37.6,.161,.069,.13,0,rnd()*6)
 for(let z=-18.5;z<=19;z++)box('paint',gold,-1.23,.007,z,.334,.014,.98)
 box('stone',cream,8.22,3.59,0,.47,7.2,38)
 box('tile',blue,7.891,.855,0,.21,1.71,38)
 box('stone',cream,-8.15,.517,0,.35,2.28,38)
 for(let s of [-1,1]){
  box('stone',cream,0,2.15,19.24*s,16.4,5.55,.5)
  box('window',cream,0,6.44,19.24*s,16.4,3.2,.28)
  box('stone',cream,0,8.99,19.24*s,16.4,2.08,.5)
  for(let i=-7;i<=7;i++)bar(iron,i,6.43,18.95*s,.089,3.18,.159)
  for(let y of [5.,6.,7.,8.])bar(iron,0,y,18.93*s,16,.113,.14)
  box('metal',dark,3,1.75,18.92*s,3.8,3.5,.17)
  plate('station',3,4.01,18.78*s,4.46,.97,s<0?0:pi)
 }
 for(let z=-17;z<=19;z+=4){
  box('window',white,-8.2,4.08,z,.084,4.99,4.15)
  box('stone',cream,-7.94,1.54,z,.52,.21,4)
  for(let j=0;j<6;j++)bar(dark,-7.98,4.08,z-2+j*.667,.105,4.96,.052)
  for(let j=0;j<7;j++)bar(dark,-7.96,1.58+j*.786,z,.128,.06,4)
  for(let j=0;j<8;j++){
   let p=z-1.9+rnd()*3.7
   if(j<4)ivy(-7.74,6.48,p,4+Math.floor(rnd()*22),.003)
   else if(rnd()>.47)bar(rust,-7.87,2.74+rnd()*2.89,p,.087,.145,1.79,rnd()-.48)
  }
 }
 // Bowstring trusses, roof lights, purlins and cast-iron support columns.
 for(let i=0;i<20;i++){
  let x=-7.6+i*.8,y=9.54-.047*x*x,roll=-Math.atan(.094*x)
  for(let z=-17;z<=18;z+=4){
   if((i===3||i===4||i===11||i===12)&&rnd()<.22)continue
   box([3,4,11,12].includes(i)?'window':'metal',iron,x,y,z,.804/Math.cos(roll),.095,4.02,0,0,roll)
  }
  bar(dark,x-.38,y-.14-.047*((x-.38)**2-x*x),0,.092,.19,38)
 }
 for(let z=-18;z<=18;z+=4){
  for(let x of [-7.8,.01,7.57]){
   pipe(0x36514a,x,3.26,z,.143,6.54)
   for(let [y,r,h] of [[.25,.292,.5],[.66,.225,.36],[.88,.251,.099],[1,.205,.09],[5.89,.226,.11],[6.18,.26,.34],[6.44,.31,.19]])pipe(iron,x,y,z,r,h)
   bar(iron,x,6.37,z,.69,.14,.46)
   for(let s of [-1,1])if(Math.abs(x+s)<8){
    link(blue,[x,4.86,z],[x+1.57*s,6.5,z],.087)
    link(iron,[x,5.79,z],[x+1.36*s,6.5,z],.054)
   }
  }
  for(let x=-8;x<8;x++){
   let H=a=>9.38-.047*a*a
   link(dark,[x,H(x),z],[x+1,H(x+1),z],.105)
   link(iron,[x,x%2?6.47:H(x),z],[x+1,x%2?H(x+1):6.47,z],.059)
  }
  bar(dark,0,6.53,z,16,.17,.18)
  bar(iron,0,6.4,z,16,.051,.37)
  if(z%8===-2||z===6||z===14){
   plate('station',7.706,3.02,z-1.03,2.71,.89,-pi/2)
   bar(dark,6.98,3.75,z,.01,.056,.138)
   link(dark,[7.72,3.71,z],[6.7,3.71,z],.043)
   pipe(iron,6.7,3.65,z,.254,.176)
   pipe(white,6.7,3.537,z,.146,.077,'y','lamp')
  }
 }
 function bench(x,z){
  for(let t of [-1.1,0,1.1]){
   for(let a of [-.29,.29])bar(dark,x+a,.256,z+t,.067,.511,.103)
   bar(iron,x,.476,z+t,.86,.092,.08)
   bar(iron,x+.348,.808,z+t,.066,.861,.077,0,0,-.17)
   if(t)bar(dark,x,.751,z+t,.765,.064,.086)
  }
  for(let i=0;i<6;i++){
   soft('timber',wood,x-.33+.129*i,.55,z,.108,.065,2.75)
   if(i<4)soft('timber',wood,x+.304+.024*i,.71+.125*i,z,.077,.101,2.75,0,0,-.17)
  }
  for(let t of [-1.1,0,1.1])for(let i=0;i<4;i++)pipe(iron,x+.259+.024*i,.71+.125*i,z+t,.014,.022,'x','metal','hex')
 }
 for(let z of [-13,-5,3,11]){
  bench(5.21,z)
  for(let x of [4.91,5.37])bar(iron,x,.087,z,.045,.075,2.55)
  for(let i=0;i<3;i++)ivy(7.53,6.26,z+i*.46,8+Math.floor(rnd()*19),-.02)
 }
 // Clock with independent shaft, bezel, winding boss and bracket.
 for(let s of [-1,1])pipe(dark,1.68+s*.23,5.64,1.98,.027,1.61)
 bar(dark,1.68,4.96,1.98,.646,.091,.189)
 pipe(dark,1.68,4.158,1.98,.847,.305,'z')
 for(let s of [-1,1]){
  add('ring','metal',0xc18d4b,1.68,4.158,1.98+s*.161,.782,.782,.75)
  add('pipe','clock',white,1.68,4.158,1.98+s*.161,.749,.015,.749,pi/2)
 }
 for(let z of [-9.9,10.09]){
  bar(dark,.69,4.42,z,1.54,.062,.103)
  plate('num',1.05,3.89,z,.82,.996)
  for(let x of [.71,1.38])pipe(dark,x,4.52,z,.022,.29)
 }
 for(let z of [-8.1,.36,8.41]){
  box('timber',wood,7.72,1.72,z,.44,3.44,3.1)
  box('ceramic',dark,7.475,1.97,z,.088,1.86,2.66)
  for(let t=-1.26;t<1.4;t+=.24)bar(iron,7.41,1.95,z+t,.056,1.85,.026)
  box('timber',wood,7.17,1.09,z,.65,.169,3.13)
  plate('tickets',7.437,3.27,z,2.86,.58,-pi/2)
  plate('poster',7.74,2.37,z+2.84,1.22,1.94,-pi/2)
 }
 plate('board',3.97,4.72,-6.02,3.46,1.08)
 for(let x of [2.77,5.17])pipe(dark,x,5.85,-6.02,.021,1.26)
 for(let i=0;i<4;i++)cable(dark,[[0,6.5,2],[2,5.18+i*.21,1.78],[5,5.5+i*.14,1.6],[7.5,6.47,2]])
 props(()=>{
  soft('metal',0xb34020,4.41,.327,3.51,.45,.65,.966)
  for(let z of [3.21,3.81])soft('metal',0x69412b,4.41,.335,z,.469,.676,.075)
  bar(iron,4.41,.732,3.51,.055,.057,.258)
  for(let z of [3.39,3.63])bar(iron,4.41,.68,z,.053,.116,.051)
  for(let z of [3.116,3.9])for(let y of [.082,.561])soft('metal',gold,4.195,y,z,.071,.126,.131)
  plate('tag',4.172,.349,3.53,.215,.237,-pi/2)
  for(let i=0;i<21;i++)box('paper',white,4.26+rnd(),.019+rnd()*.012,4+rnd()*1.9,.147,.005,.23,0,rnd()*4)
  cabinet(6.32,-16.8);extinguisher(6.06,-15.99)
  for(let [x,z] of [[7.78,6.42],[7.76,-5.89]]){
   for(let j=0;j<8;j++)ivy(x,2.71+rnd()*2.56,z+.13*j,15+Math.floor(rnd()*11),-.012)
  }
 })
 debris(730,8.68,37,-1.36)
}
export function fuel(k){
 const {cream,red,blue,iron,dark,gold,rust,white,wood}=colors
 const {rnd,pi,add,box,bar,soft,pipe,link,cable,sign,plate,props,cabinet,extinguisher,debris,caution}=k
 sign('brand','N O R T H   /   2 7','F U E L     •     M A R K E T','#033744','#bffaff',true)
 sign('cafe','MARKET','COFFEE    /    OPEN    24 H','#a22f15','#fff3cb',true)
 sign('meter','48.21','LITRES    •    95','#0e2528','#b4e3cd',true)
 sign('price','2.09','D I E S E L    +','#122627','#ffd589',true)
 sign('no1','01','SELF   SERVICE','#135051')
 sign('no2','02','SELF   SERVICE','#135051')
 sign('stop','STOP','ENGINE   OFF','#963a22')
 box('floor',0x737576,0,-.19,0,64,.38,60)
 box('metal',0x29424a,0,5.14,0,13.73,.49,8.94)
 for(let s of [-1,1]){
  bar(blue,0,5.23,s*4.47,13.81,.55,.11)
  bar(blue,6.872*s,5.23,0,.15,.55,9.13)
  for(let a of [5.43,4.972]){
   box('lamp',a>5?0x48edee:0x28a49e,0,a,4.539*s,13.96,.068,.048)
   box('lamp',a>5?0x48edee:0x28a49e,6.964*s,a,0,.041,.068,9.16)
  }
  plate('brand',s*4.76,5.21,4.544,3.27,.39)
  for(let z of [-2.98,0,2.98])box('lamp',0x8ccfd7,s*6.226,4.82,z,.079,.088,2.87)
 }
 for(let x=-6.5;x<7;x+=.47)bar(iron,x,4.88,0,.021,.053,8.93)
 for(let x of [-4.88,-2.61,1.04,3.25,5.49])for(let z of [-1.5,1.7]){
  bar(dark,x,4.817,z,1.189,.096,.71)
  box('lamp',0xc7f7ff,x,4.753,z,1.092,.061,.579)
 }
 for(let x of [-2,4.11]){
  soft('stone',cream,x,.114,.21,1.52,.23,5.74)
  for(let s of [-1,1])bar(gold,x+.712*s,.127,.21,.061,.17,5.5)
  bar(blue,x,2.55,-.64,.717,4.75,.78)
  for(let y of [.38,1.42,3.79,4.64])bar(iron,x,y,-.64,.78,.079,.81)
  plate(x<0?'no1':'no2',x,3.36,-.226,.58,.628)
  plate('stop',x,2.57,-.224,.42,.251)
  for(let s of [-1,1]){
   pipe(gold,x+s*.506,.574,2.69,.077,.989)
   for(let y of [.59,.886])pipe(dark,x+s*.506,y,2.69,.081,.087)
  }
  const z=1.12
  soft('metal',dark,x,1.33,z,1.054,2.22,.749)
  soft('metal',0x137277,x,.876,z,1.105,1.096,.78)
  soft('ceramic',0xbfd1ca,x,1.898,z,1.158,1.01,.81)
  plate('meter',x,2.074,z+.42,.889,.391)
  plate('brand',x,.781,z+.409,.781,.369)
  for(let i=0;i<3;i++){
   soft('metal',[red,gold,blue][i],x+.266*i-.266,1.453,z+.454,.226,.174,.071)
   for(let j=0;j<4;j++)bar(iron,x+.05*j-.33+.266*i,1.727,z+.425,.034,.084,.043)
  }
  for(let side of [-1,1]){
   cable(0x1e2527,[[x+side*.47,2.261,z],[x+side*.74,2.329,z],[x+side*.847,.896,z+.024],[x+side*.759,.438,z+.199],[x+side*.61,.61,z+.18],[x+side*.57,1.318,z+.17]],.039)
   bar(side<0?red:gold,x+side*.583,1.44,z+.18,.119,.416,.113,0,0,side*.111)
   link(iron,[x+side*.595,1.64,z+.19],[x+side*.532,1.795,z+.08],.028)
  }
  box('lamp',0x68d3cc,x,2.411,z+.42,1.16,.048,.045)
  extinguisher(x+.461,-.97)
 }
 // Backlit shop with shelving behind actual transparent glazing.
 box('stone',cream,0,.101,-8.79,16,.201,6.23)
 box('stone',cream,0,2.215,-11.78,15.91,4.13,.24)
 box('metal',blue,0,4.076,-9.27,16,.32,5.91)
 for(let x of [-7.8,7.8])box('tile',cream,x,2.03,-9,.298,4.,5.7)
 for(let x=-7.35;x<=7.4;x+=1.47){
  bar(dark,x,1.89,-6.56,.094,3.54,.16)
  if(x<7.)box('glass',0x6199a7,x+.735,1.9,-6.568,1.39,3.37,.031)
 }
 for(let y of [.355,2.73,3.58])bar(dark,0,y,-6.54,15.47,.131,.16)
 box('metal',blue,0,3.697,-6.434,16,.847,.24)
 plate('cafe',-.49,3.7,-6.26,4.45,.717)
 for(let s of [-1,1])box('lamp',0xff9136,s*5.26,3.66,-6.29,4.78,.073,.084)
 for(let x of [-6.,-3.,0.,3.,6.]){
  box('lamp',0xffd08b,x,3.45,-7.29,1.97,.107,.39)
  box('lamp',0xad6833,x,2.02,-11.566,2.77,3.13,.058)
  for(let a of [-1.39,0,1.39])bar(iron,x+a,1.82,-11.471,.097,3.54,.086)
  for(let y=.67;y<2.6;y+=.48){
   box('timber',wood,x,y,-9.04,2.8,.067,1.12)
   for(let j=0;j<13;j++){
    if(rnd()<.22)continue
    const h=.13+.268*rnd()
    box('ceramic',[gold,white,red,iron,blue][Math.floor(rnd()*5)],x-1.22+j*.202,y+.04+h/2,-8.576,.177,h,.156)
   }
  }
 }
 bar(dark,-9.24,3.6,1.65,1.24,7.21,.42)
 plate('price',-9.24,5.995,1.896,1.977,1.01)
 plate('brand',-9.24,6.977,1.898,2.22,.911)
 box('lamp',0xff571a,-9.24,5.364,1.896,1.79,.093,.127)
 for(let s of [-1,1])for(let j=0;j<15;j++){
  const z=-18+2.51*j
  box('stone',dark,s*(15+rnd()*2),1.12,z,3,2.18+3*rnd(),2.72)
  if(j%3===0){
   pipe(dark,s*12,3.71,z,.099,7.42)
   box('lamp',j%2?0xff7734:0x6cdaff,s*12,7.44,z,.71,.114,.25)
  }
  if(j%2===0){
   let h=6+rnd()*12
   box('metal',0x161e27,s*21.71,h/2,z,4.57,h,5.06)
   for(let y=2;y<h-1;y+=1.53)for(let a of [-1.8,-.72,.72,1.8])if(rnd()>.72)
    box('lamp',rnd()>.6?0x775535:0x27465b,s*19.403,y,z+a,.084,.422,.69)
  }
 }
 props(()=>{cabinet(-6.79,-6);extinguisher(6.76,-5.77);debris(127,21.3,20)})
}
export function works(k){
 const {cream,red,blue,iron,dark,gold,rust,white,wood}=colors
 const {rnd,pi,add,box,bar,soft,pipe,link,cable,sign,plate,flange,handle,props,cabinet,extinguisher,debris,caution}=k
 sign('wing','负三层','SUMP    /    WEST','#3d3023')
 sign('exit','楼梯间','STAIRWELL','#135b44','#bfffe2',true)
 sign('danger','08','INTAKE   LINE','#862110')
 sign('panel','P – 08','DISCHARGE')
 box('floor',0x748184,0,-.2,0,9,.4,24)
 box('stone',cream,0,5.21,0,9.48,.42,24.4)
 for(let s of [-1,1]){
  if(s===1)box('stone',cream,s*4.675,2.5,0,.39,5,24)
  else{
   box('stone',cream,-4.675,1.29,0,.39,2.58,24)
   box('stone',cream,-4.675,4.46,0,.39,1.08,24)
   let start=-12
   for(let j=0;j<=5;j++){
    let end=j===5?12:-9.6+j*4.42-1.37
    box('stone',cream,-4.675,3.25,(start+end)/2,.39,1.34,end-start)
    start=end+2.74
   }
  }
  box('tile',blue,s*4.456,.905,0,.14,1.81,24)
  box('stone',cream,0,2.49,s*12.22,9.25,5.02,.45)
  for(let i=0;i<5;i++){
   let x=s*(1.21+i*.574)
   pipe(i%2?iron:rust,x,4.29,0,.158,24,'z')
   for(let z=-11;z<12;z+=2.42)pipe(iron,x,4.29,z,.199,.127,'z')
  }
  for(let y of [.61,.91,1.35,2.04])pipe(y<1?blue:rust,s*4.13,y,0,.111,23.94,'z')
  for(let z=-11;z<=11;z+=3.67){
   box('stone',0x999484,s*4.036,2.5,z,.46,5,.454)
   box('stone',iron,0,4.81,z,8.94,.38,.44)
   bar(iron,0,4.062,z,8.73,.092,.183)
   for(let x of [-3,0,3])pipe(dark,x,4.51,z,.036,.91)
  }
 }
 for(let j=0;j<5;j++){
  let z=-9.6+j*4.42
  box('window',white,-4.402,3.245,z,.028,1.34,2.74)
  for(let i=-3;i<=3;i++)bar(iron,-4.327,3.197+i*.173,z,.102,.077,2.73)
 }
 // cut genuine apertures behind the ventilation grilles in the light model
 bar(blue,0,1.59,-11.85,2.57,3.19,.36)
 for(let x of [-1.33,1.33])bar(iron,x,1.67,-11.59,.16,3.34,.148)
 bar(dark,.0,1.08,-11.62,2.487,.09,.13)
 plate('exit',0,3.41,-11.66,1.277,.464)
 for(let i=0;i<4;i++){
  let z=-8.62+4.31*i
  box('stone',iron,3.11,.17,z,2.14,.34,2.52)
  // Compressor with inspection slots and two sides of bolted flanges.
  pipe(blue,3.19,1.041,z,.668,1.83,'z')
  for(let s of [-1,1])flange(3.19,1.041,z+.891*s,.63,'z')
  for(let j=0;j<20;j++)pipe(j%5?blue:iron,3.19,1.041,z-.733+j*.078,.694,.031,'z')
  for(let y of [.84,1.08,1.32])bar(dark,2.461,y,z,.153,.061,1.629)
  const x=2.38
  pipe(blue,x,1.829,z,.224,3.22)
  for(let y of [.81,1.,2.2,2.35])flange(x,y,z,.225)
  pipe(blue,x,3.44,z,.277,.53)
  pipe(dark,x,1.298,z+.257,.109,.594,'z')
  handle(x,1.298,z+.603,.434)
  pipe(iron,x,1.943,z+.208,.066,.49,'z')
  pipe(dark,x,1.943,z+.449,.257,.16,'z')
  add('pipe','gauge',white,x,1.943,z+.537,.223,.025,.223,pi/2)
  add('ring','metal',iron,x,1.943,z+.549,.226,.226,.205)
  plate(i===1?'bypass':i===2?'inlet':'panel',3.19,1.137,z+.959,.681,.349)
  plate(i===1?'nine':i===2?'danger':'other',2.382,.584,z+.262,.36,.262)
  bar(dark,x,.267,z,.659,.535,.641)
  for(let dx of [-.264,.264])pipe(iron,x+dx,.566,z-.169,.047,.089,'y','metal','hex')
  cabinet(-3.38,z+.19);extinguisher(-2.88,z+.97)
  for(let j=0;j<4;j++)cable(0x1b2022,[[-3.75+j*.22,2.1,z+.15],[-3.91+j*.21,2.691,z+.16],[-3.33+j*.21,3.89,z-.33],[-2.39,4.54,z-.42]])
  caution(3.11,.18,z+1.28,2.088,.151)
 }
 pipe(blue,2.38,3.47,0,.233,23.98,'z')
 for(let i=0;i<6;i++){
  let z=-10.5+i*3.96
  bar(dark,-.33,3.86,z,2.31,.21,.343)
  box('lamp',i===4?0x88b7bc:0x1c342f,-.33,3.742,z,2.25,.05,.271)
  if(i%2===0){
   plate('wing',-1.13,3.16,z,.97,.613)
   for(let x of [-1.48,-.76])pipe(iron,x,3.601,z,.019,.369)
  }
 }
 for(let i=0;i<5;i++)cable(dark,[[-3.98,4.44,1.1],[-2.34,3.13+.078*i,1.78],[.36,3.49+.064*i,1.61],[2.71,4.39,1.1]],.024)
 for(let [x,y,z] of k.r.lights){
  pipe(iron,x,(4.51+y)/2,z,.047,4.51-y)
  pipe(dark,x,y+.24,z,.173,.116)
  pipe(z<-10?0x44ffe2:0xff3711,x,y+.079,z,.117,.2,'y','lamp')
  for(let i=0;i<6;i++)pipe(iron,x+Math.sin(i)*.118,y+.081,z+Math.cos(i)*.118,.009,.23)
 }
 for(let s of [-1,1]){
  bar(dark,s*1.67,.019,0,.331,.035,24)
  for(let i=0;i<244;i++)bar(iron,s*1.67,.044,i*.0978-11.9,.326,.029,.033)
 }
 props(()=>{for(let i=0;i<3;i++)cable(dark,[[-3.72,1.31,-4.51],[-2.71,.18,-3],[-1,.07,-4.3+i*.117],[1.2,.08,-3.7],[2.19,.7,-4.23]],.019);debris(222,7.9,22.82)})
}
