namespace suv {
void backrest(float cx,float size,bool middle){
 auto f=pose({cx,.658,-.624},0,.22);
 M hide(0x544841,30);
 soft({0,.23,0},{size,.555,.146},.054,hide,8);
 soft({0,.226,.064},{size-.022,.485,.039},.018,felt.scale(.74),6);
 // Child tether cover and recessed pull.
 soft({0,.382,.083},{.084,.049,.009},.004,plastic);
 soft({0,.395,.088},{.042,.006,.002},.001,edge);
 for(int j:{-1,1})pipe({j*.022,.373,.089},{j*.022,.38,.089},.002,silver);
 pipe({-.022,.374,.089},{.022,.374,.089},.0016,silver);
 F=f;
 float y=middle?1.16:1.241,w=middle?.207:.263;
 for(int q:{-1,1}){
  pipe({cx+.067*q,1.103,-.537},{cx+.067*q,y,-.537},.0095,silver,16);
  pipe({cx+.067*q,1.134,-.537},{cx+.067*q,1.164,-.537},.017,edge,16);
 }
 auto h=pose({cx,y,-.537},0,-.103);
 soft({},{w,.166,.145},.055,leather,11);
 soft({0,-.012,.032},{w*.856,.136,.092},.042,leather.scale(.885),12);
 trace([&](float t){return V((w*.436)*powr(cosf(TAU*t),.58),-.011+.067*powr(sinf(TAU*t),.64),.06);},.00185,leather.scale(1.63),88);
 F=h;
}
void cabin(){
 soft({0,.57,-.902},{1.661,.279,2.948},.073,edge);
 soft({0,.651,.055},{1.326,.036,1.155},.013,felt,6);
 // Edge binding and runners at the wheel housings
 for(int side:{-1,1}){
  soft({side*.536,.674,.088},{.012,.002,.799},.001,rubber);
  for(int j=0;j<70;j++)box({side*.536,.6751,-.301+.011*j},{.0016,.0004,.0046},lining);
 }
 // carpet and the shallow handle for the lower compartment
 soft({0,.671,.054},{1.164,.006,1.025},.0029,felt.scale(1.16));
 box({0,.674,.436},{.153,.004,.055},edge);
 soft({0,.677,.432},{.133,.006,.037},.0028,plastic);
 soft({0,.68,.442},{.11,.006,.008},.003,silver);
 for(int s:{-1,1}){
  soft({s*.68,.706,-.037},{.241,.374,.925},.082,lining,9);
  soft({s*.765,.895,.015},{.163,.483,.947},.037,lining);
  soft({s*.722,1.106,.033},{.151,.073,.96},.024,plastic);
  // Speaker vanes, fabric pocket, pillar and a short retaining band.
  for(int j=0;j<10;j++)soft({s*.683,.95+.009*j,-.155},{.016,.005,.296},.002,black);
  soft({s*.676,.944,.265},{.02,.128,.196},.009,edge);
  for(int j=0;j<=16;j++){
   float u=.174+.011*j;
   pipe({s*.66,.889,u},{s*.66,.986,u+.009},.0023,rubber,6);
  }
  soft({s*.658,.989,.265},{.016,.013,.206},.005,plastic);
  soft({s*.669,1.064,.387},{.061,.034,.098},.009,black);
  soft({s*.637,1.064,.387},{.006,.022,.076},.003,M(0xffedbc,LIGHT));
  for(float z:{-.314f,.325f}){
   soft({s*.56,.685,z},{.045,.020,.061},.007,plastic);
   auto f=pose({s*.558,.688,z},0,0,-s*.36f);
   ring({},Y,Z,.018,.0032,silver,32);F=f;
  }
  // Trim goes back from the opening, leaving an uninterrupted path to the beltline.
  grid([&](float t,float v){float y=.67+.972*v;
   return V(s*(w(y)-.048+.028*t),y,zface(w(y),y)-.045-.122*t);},lining,7,160);
  grid([&](float t,float v){float y=1.087+.529*v;
    return V(s*mix(w(y)-.02f,.784f-.087f*v,t),y,mix(zface(w(y),y)-.16f,.106f-.234f*v,t));},M(0x9e9281,30),36,24);
  pipe({s*.781,.83,-.505},{s*.715,1.572,-.463},.056,lining,16);
  pipe({s*.819,.83,-1.495},{s*.735,1.572,-1.504},.061,lining,16);
  soft({s*.399,.885,-1.53},{.49,.611,.196},.085,leather);
  soft({s*.399,1.279,-1.504},{.27,.195,.172},.054,leather);
  for(int u:{-1,1})pipe({s*.399+.07*u,1.15,-1.504},{s*.399+.07*u,1.24,-1.504},.008,chrome);
  soft({s*.793,.794,-1.379},{.114,.57,2.481},.04,plastic);
 }
 for(int s:{-1,1})backrest(.453*s,.570,false);
 backrest(0,.335,true);
 soft({0,.892,-2.517},{1.608,.282,.567},.091,plastic);
 soft({0,1.062,-2.409},{.339,.168,.045},.02,onyx);
 ring({-.392,1.043,-2.133},X,V(0,.88,-.475),.176,.015,black,56);
 // Sill, ribs, stainless striker. Flat mat terminates before the latch.
 soft({0,.656,.614},{1.348,.045,.126},.018,plastic);
 for(int s:{-1,1}){
  soft({s*.335,.678,.612},{.54,.009,.077},.004,silver);
  for(int j=0;j<23;j++) soft({s*(.092+.022*j),.6825,.612},{.008,.003,.054},.0014,iron);
 }
 soft({0,.68,.612},{.112,.012,.074},.005,black);
 for(float x:{-.022f,.022f})pipe({x,.685,.612},{x,.702,.612},.004,chrome,16);
 pipe({-.022,.702,.612},{.022,.702,.612},.004,chrome,16);
}
}
