void addMovement(bool active){
 if(!active)return;
 auto &m=sets[0];
 if(shotID==3){
  for(int j=0;j<m.tri.size();j++){
   auto t=m.tri[j];
   V p=(t.a+t.b+t.c)/3.f;
   if(p.x< -5.025f||p.x> -4.856f||p.y<=.9801f||p.y>1.109||p.z<-.438f||p.z>-.242)continue;
   if(m.mat[j].k!=ENAMEL&&m.mat[j].k!=PAINTED)continue;
   surfaceIDs.push_back(m.mat[j]);m.tri[j]={};
   for(int i=0;i<=4;i++){
    float v=(i-2)*.5f;
    V off(v*.00044f,0,v*.00182f);
    poses[i].push_back({t.a+off,t.b+off,t.c+off});
   }
  }
 }else if(shotID==6){
  V hub(-1.971,2.773,1.858);
  for(int i=0;i<=4;i++){
   float t=(36+i/2.f)*TAU/60;
   V v=X*sin(t)+Y*cos(t),edge=X*cos(t)-Y*sin(t);
   int pos=m.tri.size();
   M hand(0xb43a20,PAINTED);
   beam(hub-v*.086,hub+v*.292,.0055,.004,hand);
   pipe(hub-v*.063,hub-v*.063+Z*.005,.018,hand,16);
   pipe(hub-Z*.013,hub+Z*.013,.019,brass,16);
   for(int j=pos;j<m.tri.size();j++){
    poses[i].push_back(m.tri[j]);if(!i)surfaceIDs.push_back(m.mat[j]);
   }
   m.tri.resize(pos);m.mat.resize(pos);
  }
 }
}
