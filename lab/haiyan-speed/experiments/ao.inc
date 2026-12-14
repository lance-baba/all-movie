// Same random cutoff and hemisphere direction. Compute both distance bands
// with one closest-hit query with the same mask and near clip as blocked().
  float limit=R(.032,1.81);
  RTCRayHit nearest{};
  nearest.ray=ray(q,w,12,1);nearest.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&nearest);
  if(nearest.hit.geomID!=RTC_INVALID_GEOMETRY_ID)ao=nearest.ray.tfar<=limit?.106:.52;
