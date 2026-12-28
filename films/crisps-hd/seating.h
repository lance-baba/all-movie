// The soft cushion and the yellow pillow are deformed from their rest mesh.
// The other seats and all surrounding decor remain in the static scene.
Mesh padded;
void extractSofa(){
 auto &fixed=sets[0];
 unsigned keep=0;
 auto inRange=[](V v){return v.x> -1.45 && v.x<-.27 && v.y>.242 && v.y<.941 && v.z> -1.713 && v.z<-.847;};
 for(size_t i=0;i<fixed.tri.size();++i){
    auto tri=fixed.tri[i];auto m=fixed.mat[i];
    bool take=false;
    if(m.k>=32&&m.k<32+home::bindings.size()&&inRange(tri.a)){
      auto mat=home::bindings[m.k-32].kind;
      take=(mat==home::Weave&&m.c.x>.48&&tri.a.x<-.8)||(mat==home::Soft&&tri.a.y<.502&&tri.a.y>.325&&tri.a.z> -1.488);
    }
    if(take){padded.tri.push_back(tri);padded.mat.push_back(m);}
    else{fixed.tri[keep]=tri;fixed.mat[keep++]=m;}
 }
 fixed.tri.resize(keep);fixed.mat.resize(keep);
}
void cushionMotion(){
 auto &mesh=sets[0];
 float push=night?hold(146.4,148.29,152,153):hold(117.36,123.79,125.29,126.26);
 float weight=actors[0].seated;
 for(int i=0;i<padded.tri.size();i++){
   auto tri=padded.tri[i];M m=padded.mat[i];
   if(home::bindings[m.k-32].kind==home::Weave){
      auto nudge=[&](V &p){
        float a=sat((p.x+1.373f)*2.45f);
        p.x-=.125*push*a*a;
        p.z-=.044*push*a;
        p.y+=.015*push*a;
      };
      nudge(tri.a);nudge(tri.b);nudge(tri.c);
   }else if(weight>0){
      auto press=[&](V &p){
        float dy=(p.y-.35f)*7;
        float d=gauss((p.x+.487f)/.203f)*gauss((p.z+1.226f)/.217f);
        float hand=gauss((p.x+.739f)/.118f)*gauss((p.z+1.069f)/.149f);
        if(frame>=1740&&frame<1885){
           float sweep=S(117.02,118.42)-.56*S(118.74,119.63)+.65*S(120.32,121.66);
           float x=p.x+.733f+.099f*sweep,z=p.z+1.042f+.062f*sweep;
           float dent=gauss(x/.098f)*gauss(z/.087f);
           p.y-=sat(dy)*.004*dent*hold(116.5,117.02,122.36,123.2);
        }
        p.y-=sat(dy)*(.021*d*weight+.007*hand*push);
      };
      press(tri.a);press(tri.b);press(tri.c);
   }
   mesh.tri.push_back(tri);mesh.mat.push_back(m);
 }
}
