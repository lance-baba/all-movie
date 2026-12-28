void camera(){
 float h=u-.5;
 exposure=night?1.209:lounge?.83:.848;shift=0;
 auto view=[&](V e,V a,float f,float push=.027){
   eye=mix(e,a,push*h)+X*(.003*sinf(1.25*t))+Y*(.0015*sinf(t*1.5));
   target=a;fov=f;
 };
 auto person=[&](int id,float dx,float dz,float dy,float f,float push=.04){
   auto a=actors[id];V p=a.p+V(0,id?1.506:1.575,.079+a.lean*.52);
   view(p+V(dx,dy,dz),p+X*((id?-1:1)*.052),f,push);
 };
 auto detail=[&](V p,float x,float y,float z,float f,float push=.049){
    view(p+V(x,y,z),p,f,push);
 };
 if(cue("CountIn"))view({.052,1.349,.785},{.04,1.135-.087*u,.152},.511,.012);
 else if(cue("SideCount"))view({.088,1.118,.752},{-.028,1.010,.175},.443,.037);
 else if(cue("Dish"))view({-1.467,1.268,.687},{-2.16,.891,.334},now<100?.574:.479,.054);
 else if(cue("Prove"))person(0,.195,.735,.028,.567,.069);
 else if(cue("Thought"))person(0,.226,.695,.051,.566,.025);
 else if(cue("Stare"))person(0,.138,.741,.024,.472,.096);
 else if(cue("Confess"))person(1,-.196,.683,.038,now<166?.528:.469,.036);
 else if(cue("Shut"))detail(jar(1)+Y*.123,-.101,.086,.221,.486,.065);
 else if(cue("ValveProfile"))detail(cover(1)+Y*.012,.11,.055,.207,.40,.022);
 else if(cue("High"))detail(cover(0)+Y*.013,.11,.055,.207,.40,.022);
 else if(cue("Ask"))person(0,.249,.743,.067,.573,.058);
 else if(cue("Sleeper")||cue("SleepTalk")){
    V q=actors[0].p+V(.011,1.516,-.062);
    view(q+V(.351,.094,.769),q,cue("SleepTalk")?.598:now<100?.787:.634,.051);
 }
 else if(cue("Whisper"))view({-.09,1.373,.432},{-.077,1.326,-.875},.732,.016);
 else if(cue("Accomplice"))view({-.375,1.476,-.285},{.164,1.525,-.644},.562,.03);
 else if(cue("Ear"))person(0,-.358,.819,.066,.583,.039);
 else if(cue("Bet"))person(1,-.804,.479,-.048,.501,.084);
 else if(cue("Phone"))detail(phone()+Y*.005,-.013,.178,.067,1.05,.029);
 else if(cue("Replay"))detail(phone()+Y*.005,.008,.196,.081,.948,.035);
 else if(cue("Swan"))view({.05,1.037,2.935},{0,.891,1.08},1.141,.027);
 else if(cue("Encore"))view({-.063,1.272,2.948},{.008,1.312,1.12},.974,.032);
 else if(cue("Shoes"))view({0,.333,2.778},{0,.263,1.12},.681,.049);
 else if(cue("Stolen"))view({-.021,1.55,.615},{.264,1.463,-.176},.486,.076);
 else if(cue("Lap"))view({-1.004,.938,.019},{-.501,.687,-1.042},.513,.043);
 else if(cue("Buzz"))detail({-.019,.516,-1.142},.083,.292,.216,.545,.095);
 else if(cue("Seam"))detail({-.86,.563,-1.171},-.054,.254,.374,.751,.067);
 else if(cue("Bite")||cue("Last")){auto a=actors[0].p;view(a+V(-.172,1.561,.936),a+V(.073,1.524,.228),.656,.08);}
 else if(cue("Wide"))view({1.42,1.38,1.522},{-.55,.932,-.881},.658,.028);
 else if(cue("Sofa")&&!night)view({-.621,1.243,1.577},{.111,1.22,-.846},.61,.049);
 else if(cue("Sofa"))view({-1.344,1.36,.681},{-.488,1.107,-1.044},.638,.046);
 else if(cue("Face"))person(0,.354,.703,.075,.552,.037);
 else if(cue("Drop")||cue("Bits")||cue("Full")||cue("Less")){
    V a=jar(cue("Bits")?2:1)+Y*.065;
    if(cue("Drop"))detail(a+V(.045,0,.073),.265,.437,.493,.71);
    else if(cue("Full"))detail(a,-.14,.341,.238,.56);
    else if(cue("Less"))detail(a+Y*.059,.049,.139,.386,.657,.091);
    else detail(a,.11,.256,.302,.61);
 }
 else if(cue("Remote"))detail({.334,.447,.078},.116,.242,.287,.539);
 else if(cue("Hide"))view({-1.686,1.193,-.234},{-.74,.881,-.912},.81,.088);
 else if(cue("Button"))detail(highPump(),.176,.338,.379,.512,.119);
 else if(cue("Bag"))detail({3.431,.775,.401},-.645,.017,-.165,.49,.117);
 else if(cue("Bench"))detail({3.296,.783,.50},-1.042,.314,.496,.691);
 else if(cue("Reveal"))detail({3.31,.765,.484},-.302,.382,.186,.62,.25);
 else if(cue("Door")||cue("Leave"))view({.602,1.419,.331+h*.17},{2.822,1.055,-.167},.898);
 else if(cue("Return"))view({1.563,1.62,.488},{2.93,1.5,-.65},.43,.079);
 else if(cue("Walk"))view({1.72+h*.22,1.15,1.941},{.98,.912,-.638},.78,.085);
 else if(cue("Side"))view({-1.594,1.349,1.088},{.155-.8*u,1.257,-.664},.658);
 else if(cue("Stop"))person(0,.29,.864,.015,.615);
 else if(cue("Sit"))view({-2.059,1.049,.776},{-.452,.899-.154*u,-.964},.892);
 else if(cue("Table"))view({.891,.696,.877},{-.081,.591,-.065},.569);
 else if(cue("Pillow"))view({-1.016,.946,-.642},{-.719-.037*u,.517,-.976-.032*u},.453,.018);
 else if(cue("Search"))view({-1.603,1.041,-.125},{-.668,.843-.04*u,-1.081},.764,.031);
 else if(cue("Found"))view({-1.472,1.08,.092},{-.688,.885+.201*u,-.966},.83);
 else if(cue("Inspect"))view({.038,1.25,.187},{-.516,1.142,-.955},.71,.053);
 else if(cue("Her"))person(1,-.89,.534,-.08,.604);
 else if(cue("Rise"))view({1.245,1.103,1.41},{-.127,.902+.103*u,-.869},.79);
 else if(cue("Window"))view({.115,1.389,.081},{-1.532,1.303,-.775},.842);
 else if(cue("Sill"))view({-1.461,1.313,-.147},{-2.117,1.079,-.883},.624);
 else if(cue("Coffee"))view({1.416,1.297,.38},{2.334,1.131,-.096},.676);
 else if(cue("Turn"))view({-.49+.06*h,1.53,.683},{-.862+.22*h,1.458,-.783},.654,.042);
 else if(cue("Peer"))view({1.895,1.433,.171},{1.49,1.428,-.74},.787);
 else if(cue("Pack"))view({-.87,1.367,1.24},{.67-.21*u,1.284,-.21},.76);
 else if(cue("Arrive"))view({.748,1.255,1.594},{-.31,1.288,-.258},.717);
 else if(cue("Three"))detail(origin+V(.03,.115,.068),.09,.32,.609,.62);
 else if(cue("Catch"))detail(origin+V(.033,.16,.087),.127,.34,.573,.659);
 else if(cue("Level"))detail(jar(1)+Y*.057,-.067,.054,.441,.504,.061);
 else if(cue("Man")&&now>159)person(0,.478,.75,.02,.552,.043);
 else if(cue("Man"))person(0,.294,.811,.021,.646,.032);
 else if(cue("Woman")&&t>83&&t<88)view({.388,1.607,.69},{.367,1.496,-.239},.674);
 else if(cue("Woman"))person(1,-.303,.744,.03,.666);
 else if(cue("Realize"))person(0,.341,.72,.09,.574,.137);
 else if(cue("Cross"))view({.739,1.644,.213},{-.224,1.533,-.307},.566);
 else if(cue("Answer"))view({-.735,1.626,.195},{.231,1.487,-.271},.578);
 else if(cue("Valve")||cue("Green")||cue("Red")){
    auto c=cover(cue("Red")?0:1);
    detail(c,.032,.216,.207,.546,.073);
 }
 else if(cue("Gap"))view({-.764,1.693,.811},{-.226,1.342,-.195},.832,.082);
 else if(cue("Unsealed"))detail(origin+V(-.204,.1,.069),.023,.421,.41,.548);
 else if(cue("Set"))detail(origin+V(-.273,.139,.051),-.195,.279,.616,.71);
 else if(cue("Lid"))detail(origin+V(-.17,.146,.063),.051,.345,.492,.65);
 else if(cue("Align"))detail(origin+V(-.14,.195,.061),.014,.114,.464,.63);
 else if(cue("Dock")||cue("Remove"))detail(origin+V(-.248,.216,.044),-.079,.212,.569,.672,.096);
 else if(cue("Press"))detail(cover(0)+Y*.085,t<200?.066:.102,.242,.281,.552,.076);
 else if(cue("Leak")||cue("Good"))detail(cover(0)+Y*.034,.071,.048,.283,.615,.065);
 else if(cue("Top"))detail(cover(0)+Y*.038,.079,.386,.066,.653,.051);
 else if(cue("Listen"))view({.412,1.165,1.083},{-.052,1.379,-.186},.729);
 else if(cue("Lift")||cue("Retry"))detail(cover(0)+Y*.144,.042,.228,.496,.693);
 else if(cue("Crumb")||cue("Wipe"))detail(pump()+V(0,-.008,.036),.015,.036,.287,cue("Crumb")?.391:.651,.102);
 else if(cue("Hold"))detail(origin+V(.016,.24,.061),.17,.175,.59,.646);
 else if(cue("Bottom"))detail(jar(1)+Y*.055,.07,-.088,.38,.47,.098);
 else if(cue("Cap"))detail(cover(1),-.066,.158,.298,.53);
 else if(cue("WideK"))view({-.47,1.57,1.688},{.032,1.296,-.188},.825);
 else view({-.123+h*.112,1.568,1.223},{0,1.388,-.164},.695,.065);
 focusDist=(target-eye).len();
 iris=.0024+.0038*sat((focusDist-.41)/.75);
}
void checkRoute(int i){
 static V prev;static int last=-99;
 V delta=eye-prev;float step=delta.len();int intersect=0;
 if(last==i-1&&i!=shot.start&&step>1.e-7){auto h=ray(prev,delta.unit(),step);h.tnear=0;rtcOccluded1(world,&h);intersect=h.tfar<0;}
 fprintf(stderr,"ROUTE %d %.6f %d %s %d\n",i,step,shot.start,shot.name,intersect);
 last=i;prev=eye;
}
