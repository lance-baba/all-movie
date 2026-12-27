bool wide(){
 return frame<39||(frame>=163&&frame<246)||(frame>=333&&frame<399)||(frame>=468&&frame<569)||frame>=613;
}
void camera(){
 bool pair=frame>=504;
 if(wide()){
  target=origin+V(0,.365,.166);
  eye=target+V(pair?-.13:-.274,.339,pair?-1.72:-1.66);
  fov=pair?.632:.648;
 }else{
  target=origin+V(0,pair?.198:.149,.01);
  eye=target+(frame<216?V(.285,.312,-.593):frame<360?V(.414,.422,-.45):pair?V(.17,.32,-.698):V(.04,.61,-.535));
  fov=frame>=360&&!pair?.563:.541;
 }
 auto reverse=[](V v){return origin+(v-origin)*V(-1,1,-1);};eye=reverse(eye);target=reverse(target);
 focusDist=(target-eye).len();exposure=.88;shift=0;iris=.001;
}
