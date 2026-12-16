// The first four seconds use the unchanged launch. All lengths in metres.
void settle(V hip,V sh,int j,V& elbow,V& wrist){
 float open=ease(19.5,20.54,T),fold=ease(22.08+.058*j,23.74+.058*j,T);
 if(open<=0)return;
 float raise=.069+.029*j+.03*sin(4*T+j);
 V out=sh+V(.552*j,raise,.067);
 V finish=hip+V(.039*j,.194+.038*j,.205-.017*j);
 // Lead with the elbows. The wrists must pass outside the ribs, then behind.
 float arc=sin(PI*fold);
 V goal=mix(out,finish,fold)+V(.086*j,-.185,.174)*arc;
 V v=goal-sh;
 V axis=v.unit();
 float span=clamp(v.len(),.17f,.569f);
 V pole=mix(V(j*.13,-1,.42),V(j,.06,.62),ease(.13,.8,fold));
 V bend=(pole-axis*pole.dot(axis)).unit();
 float l=(span*span+.302*.302-.269*.269)/(2*span);
 V joint=sh+axis*l+bend*sqrtf(max(0.f,.302f*.302f-l*l));
 V forearm=mix(wrist-elbow,sh+axis*span-joint,open);
 elbow=sh+mix(elbow-sh,joint-sh,open).unit()*.302;
 wrist=elbow+forearm.unit()*.269;
}
