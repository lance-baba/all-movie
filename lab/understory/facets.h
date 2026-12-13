// Filtered relief, sediment and open pores share a spatial signal across
// diffuse reflectance, normal and specular response.
V triSlope(V p,float size,V n,float k){
 float a=noise(p);
 V g=V(noise(p+X*size),noise(p+Y*size),noise(p+Z*size))-a;
 return n-(g-n*g.dot(n))*k;
}
V closeNormal(const Hit &h){
 if(h.face<firstSmooth||h.face-firstSmooth>=blend.size()||flags&2)return h.normal;
 auto &p=blend[h.face-firstSmooth];
 V n=p.a*(1-h.u-h.v)+p.b*h.u+p.c*h.v;
 if(n.dot(h.normal)<0)n=-n;
 return mix(h.normal,n,.84f).unit();
}
float soaked(V p){
 if(p.y>1.08f)return 0;
 float s=fbm(p*3.41,3)-.5f;
 return remap(.137f,.019f,p.y-.114f*s)+.46f*rill(p)*remap(-5.2,-5.7,p.z);
}
Finish woodSkin(V p,V n,M m){
 // Streaks follow the stem, then turn outward at the swollen root collar.
 V r=p-foot;
 float a=atan2f(r.z,r.x);
 float root=remap(.84,.12,r.y);
 float arc=sin(a*8+.45f)+.47f*sin(14*a+.17);
 V texture=V((a+PI)*31,r.y*5,0);
 texture.x+=fbm(p*3,4)*3.42+root*arc;
 V q=texture+V(0,0,12);
 float crack=fbm(q,4)-.214f*remap(.104,.018,abs(noise(q*.69f)-.51f));
 float cell=fbm(p*56,3),grit=noise(p*373);
 float tone=remap(.29,.66,crack+.52*(cell-.5)+.136*(grit-.5));
 float age=fbm(p*3.11f,4);
 float fuzz=remap(.52,.665,age+.18*(cell-.5)+.124f*root+.144f*n.y+.07f*(grit-.5)-.062f);
 fuzz=sat(fuzz*.81f+pad(p)*.648f+.163f*(cell-.51f));
 float flake=remap(.58,.644,cell+age*.48-.274);
 float scale=fbm(p*14.f,4)+.187f*cell+.074f*grit;
 float patch=remap(.768,.812,scale);
 V bark=mix(V(.029,.018,.014),V(.211,.143,.087),tone);
 bark=mix(bark,V(.329,.332,.241),flake*.58f);
 bark=mix(bark,V(.317,.335,.289),patch*.67f);
 V moss=mix(V(.026,.042,.011),V(.157,.186,.048),sat(cell*2-.51));
 V c=mix(bark,moss,fuzz)*(.71f+.44f*grit+.41f*(cell-.5f));
 float dx=noise(q+X*.27)-noise(q);
 V tangent=Y.cross(r).unit();
 n=(n+tangent*(dx*1.75)).unit();
 n=triSlope(p*77,.33,n,.744f+fuzz*.47).unit();
 return {c,n,soaked(p)*.58f};
}
Finish mineral(V p,V n,M m){
 float detail=fbm(p*28.42,4);
 float grain=noise(p*271),pits=fbm(p*123,3);
 float regional=fbm(p*1.824,5);
 float rain=fbm(p*V(11,.811,12)+V(detail*.35),4);
 float streak=fbm(p*V(2,33,3)+regional*3.18f,4);
 float silt=remap(.43,.76,.423*regional+.32*rain+.257*detail+.2f*(pits-.5));
 float pores=remap(.352,.243,pits+.314f*(detail-.5));
 float track=channel(p);
 float up=sat(n.y),run=0,seam=0;
 float wet=soaked(p);
 if(m.k==riser){
  run=rill(p);
  float face=1-fabsf(n.y);
  float recess=sat((ground(p-Z*.043)-p.y)*16.f);
  seam=up*recess+remap(.042,.001,fabsf(remainderf(p.y-.163f,.154f)))*face*.62f;
  wet=sat(.123f+.346f*seam+.64f*run+.84*(regional-.41f)+.44f*(detail-.53));
 }
 if(m.k==paving)wet=sat(wet+.37*(regional-.28f));
 float bloom=.52f*regional+.23f*detail+.12f*pits+.13f*rain+.091f*up+.084f*wet
   +.07f*seam+.056f*(grain-.5f)-.086f*track;
 float green=remap(.579,.632,bloom);
 if(m.k==pebble)green*=remap(.324,.585,regional);
 if(m.k==loam)green*=.63;
 green=max(green,remap(.061,.76,pad(p)+.486f*(pits-.5f)+.304f*(grain-.53f)));
 float dust=remap(.566,.679,.66f*detail+.34f*streak+.27f*(grain-.5f));
 V calcite=mix(V(.283,.262,.208),V(.521,.483,.413),streak);
 V c=mix(m.c,calcite,.631f*dust);
 c=c*(.62f+.58f*regional+.445f*(detail-.5)+.43f*(grain-.5f))*(1-.65*pores);
 c=c*mix(V(1),V(.342,.314,.233),sat(silt+.32f*run+.57f*seam));
 V moss=mix(V(.026,.037,.012),V(.165,.225,.057),sat((detail-.25f)*2.02f+grain*.44f-.21f));
 c=mix(c,moss,green)*(1-.49f*wet);
 // Exposed course lines, sand inclusions and sparse chalk crust.
 float line=fbm(p*V(4.3,66,5)+regional*3,3);
 c=c*(.86f+.29f*line);
 c=mix(c,V(.517,.493,.41),.36f*remap(.66,.76,detail+.21f*(pits-.46f))*(1-wet));
 n=triSlope(p*22,.33f,n,.382f).unit();
 n=triSlope(p*108,.32f,n,.53f+green*.77f+pores*.37f).unit();
 if(green>.032f)n=triSlope(p*316,.25f,n,green*1.24f).unit();
 return {c,n,sat(wet*(1-green*.83f))};
}
