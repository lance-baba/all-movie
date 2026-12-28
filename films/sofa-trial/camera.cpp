void camera(){
 exposure=.825;iris=.0035;
 auto see=[](V e,V aim,float high){
  eye=e;target=aim;focusDist=(eye-target).len();fov=high/focusDist;
 };
 auto head=[&](int i,float h,float az,float offset,float lead,float drop=.082){
   V chin=faceCenter(i),d=turn(az);
   V into=d.cross(Y);
   see(chin+d*(.94-.091*u)+Y*offset,chin-Y*drop+into*lead,h*(1-.065*u));iris=.013;
 };
 if(cue("Offer")){
   see({-.037+.087*u,1.267+.093*u,1.25+.86*u},{.012-.024*u,1.1+.081*u,-.02},.965+1.033*u);iris=.007;
 }else if(cue("Deal"))head(0,.787,.472,.039,-.044,.115);
 else if(cue("Try"))head(2,1.026,-.633,.038,.063,.172);
 else if(cue("Proud"))head(0,.867,.364,.019,-.055,.133);
 else if(cue("Uncover")){
   see({.137,1.512,-.12},{-.061,.577,-1.111},1.196-.093*u);
 }else if(cue("Nozzle")){
   V p=nozzle();
   see({-.451,1.155,p.z-.089},{0,.56,p.z+.061},.582-.078*u);iris=.002;
 }else if(cue("Water")){
   V p=nozzle();
   see({-.24,1.012,p.z-.112},{0,.557,p.z+.053},.394+.051*u);iris=.0016;
 }else if(cue("Ask"))head(2,.739,-.445,.045,.029,.056);
 else if(cue("Caught")){
  float pan=S(16.98,17.64);
  head(0,.742+.148*pan,.688+.046*pan,.029,-.003+.064*pan,.112);
  focusDist+=.44*pan;iris=.0053;
 }
 else if(cue("Sold")){
  see({-.16+.65*u,1.301,1.674+.66*u},{.151+.55*u,1.162,-.261+.268*u},1.674+.15*u);
 }else if(cue("Stripe")){
  see({-.396+.226*u,1.21-.156*u,-.386},{0,.503,-1.157},1.318-.49*u);
 }else if(cue("Panic"))head(0,.561,.732,-.111,-.037,.061);
 else if(cue("Under")){
  float raised=S(25.33,26.41);
  see({-.086+.081*u,1.428,-.115},{0,.743-.143*raised,-1.277},1.472-.407*raised);
 }else if(cue("Realize"))head(0,.563,.76,-.093,-.037,.074);
 else if(cue("Hide")){
  see({-.111+.046*u,1.531,-.342},{0,.579,-1.133},1.026+.156*u);
 }else if(cue("Suggest"))head(1,.864,-.659,.078,.027,.186);
 else if(cue("Sell"))head(0,.587,.66,.019,-.014,.079);
 else if(cue("Lend")){
  see({-.57,1.44,1.181},{.198,1.302-.056*u,-.076},1.126+.08*u);
 }else if(cue("Phone"))head(0,.802,-.349,.006,-.015,.111);
 else if(cue("Answer"))head(2,1.014,.492,.053,.033,.165);
 else if(cue("Bargain"))head(0,.578,-.286,.035,-.012,.065);
 else if(cue("Rule"))head(2,.974,.506,.009,.029,.152);
 else if(cue("Decoy")){
  see({.147,1.438,.97},{.103-.19*u,1.19,.107},1.094-.062*u);
 }else if(cue("Lift")){
  exposure=.73;
  see({-.058+.046*u,1.146,2.976-.313*u},{0,1.131,-.209+.598*u},2.956-.171*u);
 }else if(cue("Measure")){
  exposure=.75;
  head(2,.789,-.832,.037,.027,.064);
 }else if(cue("One")){
  exposure=.73;
  float wide=S(57.21,59.37);
  V aim=mix(V(-.463,1.474,.21),V(0,1.102,.235),wide);
  see(mix(V(-.96,1.573,1.179),V(-.266,1.208,2.939),wide),aim,1.014+1.878*wide);
 }
}
