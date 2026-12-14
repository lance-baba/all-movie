"""Measure a single identified shaft in a rectilinear image, without editing it."""
from math import atan2, sin, tan, radians, degrees, hypot, isfinite
from statistics import median
from common import need


def measure(pose,width,points):
    # Pose is from the renderer. Positive image y runs downwards.
    _,_,_,_,_,_,fov,_,z,r,b=pose
    need(z>1e-5 and 0<fov<180 and width>0,"sun behind camera or invalid projection")
    focal=width*.5/tan(radians(fov*.5))
    x,y=width*.5+focal*r/z,width*.25-focal*b/z
    need(len(points)>=3 and len({tuple(p) for p in points})>=3,"pick at least 3 distinct points")
    samples=[]
    for u,v in points:
        need(0<=u<width and 0<=v<width/2,"point outside image")
        radius=hypot(u-x,v-y)
        need(radius>1 and isfinite(radius),"point too close to sun")
        samples.append((atan2(v-y,u-x),radius))
    base=samples[0][0]
    rel=[(degrees(a-base)+180)%360-180 for a,_ in samples]
    need(max(rel)-min(rel)<90,"check shaft identity")
    offset=median(rel)
    distances=[round(d*sin(radians(a-offset)),3) for a,(_,d) in zip(rel,samples)]
    return {"sun_px":[x,y],"angle_spread_deg":round(max(rel)-min(rel),3),
            "perpendicular_px":distances,"max_abs_px":max(map(abs,distances))}
