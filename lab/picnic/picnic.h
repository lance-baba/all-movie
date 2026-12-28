// Bag geometry and packed contents from ../parking/cargo.h, without the grocery branch.
namespace suv {
const M canvas(0x306666,29),piping(0x194340,28),twill(0xe6d4a7,29),strap(0x99542b,30),shellcoat(0xd5892e,17),welt(0x773e20,30);
void strapLoop(float s){
 const vector<V> path={{-.111,.137,s*.168},{-.099,.188,s*.191},{-.058,.119,s*.202},{.007,.086,s*.205},{.084,.134,s*.195},{.106,.188,s*.18},{.113,.13,s*.169}};
 grid([&](float u,float t){
  V dir=(spline(path,t+.001f)-spline(path,t-.001f)).unit();
  return spline(path,t)+dir.cross(Z).unit()*((u-.5)*.021);},strap,5,56);
 for(float u:{-.01f,.01f})trace([&](float t){return spline(path,t)+(spline(path,t+.001f)-spline(path,t-.001f)).unit().cross(Z).unit()*u;},.0016,welt,60);
}
void tote(V base,float yaw,bool filled){
 auto f=pose(base,yaw,0);
 // Firm bottom and soft sidewalls. The two chambers have independent contents.
 soft({0,.009,0},{.461,.018,.322},.008,piping);
 for(int s:{-1,1}){
  soft({0,.094,s*.156},{.46,.174,.013},.006,canvas,7);
  soft({s*.221,.094,0},{.017,.174,.304},.008,canvas);
  soft({0,.18,s*.156},{.46,.009,.017},.004,piping);
  soft({s*.222,.18,0},{.019,.009,.307},.004,piping);
  for(int j:{-1,1}){
   soft({j*.111,.094,s*.164},{.029,.172,.004},.002,twill);
   soft({j*.111,.144,s*.167},{.025,.061,.005},.002,strap);
   pipe({j*.111,.133,s*.17},{j*.111,.133,s*.172},.0045,brass,14);
   soft({j*.224,.092,s*.155},{.013,.173,.017},.006,piping);
   for(int k=0;k<22;k++)box({j*.111+.009,.011+.005*k,s*.1665},{.0008,.0026,.0005},iv);
  }
  strapLoop(s);
 }
 soft({-.066,.091,0},{.012,.149,.307},.005,canvas);
 soft({-.145,.086,-.015},{.137,.137,.011},.005,canvas);
 soft({.07,.063,.165},{.072,.034,.004},.0017,twill);
 ring({.07,.063,.168},X,Y,.009,.0012,piping,28);
 if(filled){
  kit::flask({-.146,.018,.065},.31,true,{});
  // Rolled plaid napkin and stacked lunch containers
  pipe({-.146,.018,-.084},{-.146,.224,-.084},.053,twill,64);
  for(int j=0;j<5;j++)ring({-.146,.224,-.084},X,Z,.0095*(j+1),.0025,j%2?iv:welt,52);
  for(int j=0;j<5;j++)ring({-.146,.182+.008*j,-.084},X,Z,.053,.00185,crimson,64);
  kit::lunch({.078,.018,.063},0,true,{});
  kit::lunch({.078,.106,.063},0,true,{});
  soft({.076,.072,-.081},{.255,.106,.123},.023,twill);
  for(int j=-1;j<=1;j++)home::mandarin({.074+.077*j,.157,-.073},.038,j+1);
 }
 F=f;
}
}
