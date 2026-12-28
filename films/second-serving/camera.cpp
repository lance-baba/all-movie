struct View {float time;V from,to;float angle;};
View pairShot(float s,float bias=0){
 return {s,V(bias,.61,1.172),V(.019-bias*.14,.428,-.147),.727};
}
View actorShot(float s,int id,float dolly=0){
 float m=id?1:-1;return {s,{m*.102,.681f,.753f+dolly},{m*.326,id?.55f:.589f,-.192f},.59f};
}
View tableShot(float s,float x=0,float y=.114,float dolly=0,float side=0){
 return {s,{x*.55f+side,.401f+dolly*.46f,.551f+dolly},{x,y,.064},.632f};
}
void camera(){
 static View track[]={
 tableShot(0,0,.10,.132,-.11),tableShot(4,.006,.165,.104,-.067),tableShot(9,.01,.161,.064),
 pairShot(13.7,-.12),pairShot(17,-.05),actorShot(21,1,.12),pairShot(25,.12),pairShot(29,.095),
 actorShot(34,0),actorShot(37,0,-.035),pairShot(40,-.1),
 tableShot(44.5,0,.118,-.11,-.085),tableShot(49,.002,.126,-.088,-.026),
 actorShot(53,0,.03),pairShot(57,.073),tableShot(60,.018,.21,.085),tableShot(64,.028,.184,.061,.075),
 pairShot(67.7,.177),actorShot(71,1),pairShot(74.8,-.044),pairShot(78,-.087),
 tableShot(82,-.11,.188,.09,-.06),tableShot(87,-.105,.17,.022,.04),pairShot(92,.129),
 pairShot(96,.07),tableShot(100,-.105,.159,.121,.086),tableShot(105,-.11,.132,-.033,.051),
 actorShot(109.9,0,.063),pairShot(113.9,-.135),tableShot(118,-.094,.155,.036,.073),
 tableShot(123.9,-.092,.146,-.169,.064),tableShot(126,-.093,.146,-.159,.066),
 tableShot(130,-.143,.182,.094,.004),tableShot(133,-.175,.141,.139,-.041),pairShot(137.5,-.144),
 tableShot(141,-.084,.167,.085),tableShot(144,.02,.253,.041,.045),pairShot(148,.112),
 actorShot(151.5,0,.139),pairShot(154,.037),pairShot(156,-.019),
 tableShot(160,-.101,.111,-.023,.056),tableShot(163,-.095,.119,-.052,.047),
 pairShot(167.4,.094),tableShot(172,-.158,.101,.148,-.092),tableShot(176,-.131,.125,.093,-.087),
 tableShot(180,-.097,.138,-.131,-.044),tableShot(185,-.099,.181,-.068,.013),
 pairShot(189,.147),tableShot(193,.318,.187,.086,.067),tableShot(196,.283,.253,.086,.12),
 tableShot(201,.041,.316,.158,.077),tableShot(206,-.085,.216,.031,.124),
 tableShot(211,-.096,.193,-.066,.106),tableShot(213,-.094,.20,-.064,.082),
 pairShot(217,.041),tableShot(221.4,-.096,.193,-.01,-.116),tableShot(225,-.092,.20,-.059,-.116),
 tableShot(228.4,-.051,.254,.101,-.081),tableShot(232,-.096,.137,-.092,.054),
 tableShot(236,-.103,.127,-.047,.075),pairShot(241,.113),actorShot(245,0,.138),
 pairShot(249,.051),actorShot(252,1,.12),pairShot(257,-.089),
 {263,{.05,.523,.585},{-.168,.366,-.028},.605}, {268,{.018,.489,.51},{-.169,.346,-.046},.57},
 actorShot(272,0,.067),pairShot(276,-.075),actorShot(280.4,1,.05),pairShot(284,.102),
 tableShot(289,-.147,.257,.102,-.078),tableShot(294,-.162,.299,.012,-.023),tableShot(298,-.153,.289,-.013,.01),
 pairShot(302,.144),pairShot(307,.083),tableShot(311,.032,.134,.038,.098),
 tableShot(315,.062,.144,.13,.068),tableShot(318.2,.106,.123,.1,-.027),
 tableShot(322,.02,.149,-.01,-.107),pairShot(326,-.097),actorShot(329.8,1,.084),
 pairShot(334,.061),actorShot(338.1,0,.067),pairShot(342.5,-.125),
 tableShot(346,.109,.165,.121,.072),tableShot(350,.22,.20,.144,.127),
 tableShot(354,.056,.177,.052,.092),tableShot(358,.02,.185,-.049,.067),tableShot(362,.02,.181,-.06,-.049),
 pairShot(365.5,-.085),tableShot(369,.023,.218,.091,-.018),tableShot(372,.045,.407,.011,-.064),
 tableShot(376,.037,.409,-.057,-.008),tableShot(381,.046,.389,.017,.063),
 tableShot(385,.024,.201,-.041,.06),tableShot(391,.023,.188,-.05,-.075),
 tableShot(396,.023,.193,.045,-.085),pairShot(401,.035),pairShot(405,.055),
 tableShot(409,.009,.11,.07,-.121),tableShot(413,-.125,.1,-.013,-.05),tableShot(418,-.139,.075,-.135,.031),
 tableShot(422,.017,.08,-.137,.064),tableShot(426,.193,.082,-.147,.095),
 tableShot(431,.102,.106,.048,.116),tableShot(435,.088,.111,.058,.085),
 tableShot(439,.028,.183,.061,.067),pairShot(443.3,-.107),actorShot(447,0,.041),pairShot(451,-.086),
 actorShot(454,1,.116),pairShot(458,.065),pairShot(462,.106),
 {467,{.232,.665,1.05},{-.227,.513,-.321},.696},
 {471,{.294,.695,1.02},{-.258,.506,-.33},.712},pairShot(475,.041),actorShot(478,0,.041),
 actorShot(480.4,0,.018),pairShot(483,-.101),pairShot(485,-.061),
 actorShot(488,1,.049),pairShot(492,.096),tableShot(497,.071,.126,.085,.069),
 tableShot(501,.138,.106,.004,.027),tableShot(505,.099,.137,.045,-.037),
 pairShot(509.5,-.09),actorShot(513.5,0,.114),pairShot(517,-.037),
 tableShot(521,.027,.123,.033,.048),pairShot(525.1,.075),pairShot(529,.117),
 actorShot(533,0,.078),pairShot(536,.055),pairShot(540,.022)
 };
 int k=1;while(track[k].time<t)k++;
 auto a=track[k-1],b=track[k];float u=S(a.time,b.time);
 eye=origin+mix(a.from,b.from,u)+V(.008*pulse(9.1,0),.003*pulse(6.01,3),.004*pulse(12,.61));
 target=origin+mix(a.to,b.to,u);
 focusDist=(target-eye).len();fov=mix(a.angle,b.angle,u);
 iris=.0019+.0024*sat((focusDist-.41)/.78);exposure=.858+.032*sat((1-focusDist)*1.86);shift=0;
}
void checkRoute(int i){
 static V prev;
 V motion=eye-prev;float len=motion.len(),gap=.4;int cross=0;
 if(i&&len>1.e-7){auto h=ray(prev,motion.unit(),len);h.tnear=0;rtcOccluded1(world,&h);cross=h.tfar<0;}
 for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++)if(x||y||z){
  RTCRayHit h{};h.ray=ray(eye,V(x,y,z).unit(),gap);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&h);gap=min(gap,h.ray.tfar);
 }
 prev=eye;
 fprintf(stderr,"ROUTE %d %.6f %.6f %.6f %.6f %d\n",i,gap,run(),raised(),openLid(0),cross);
}
