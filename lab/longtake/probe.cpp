// Geometry-only camera tests on the approved kitchen. No actor or product assets.
#define main kitchen_stills_entry
#include "../kitchen/main.cpp"
#undef main
#include <fstream>
#include <iomanip>
#include <iostream>

static float firstHit(V p,V v,float length) {
    RTCRayHit h{};
    h.ray=ray(p,v,length);
    h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
    rtcIntersect1(world,&h);
    return h.ray.tfar;
}

int main(int argc,char** argv) {
    if (argc!=3) return 2;
    scene=3; seed=1731; stepSize=.116f; state=2; home::begin(); kitchen();
    commit();
    ifstream route(argv[1]);
    if(!route) return 3;
    bool stills=string(argv[2])=="stills";
    if(stills) {
        ifstream light("volume.bin",ios::binary);
        if (!light.read((char*)probes,sizeof probes)) return 4;
    }
    cout<<setprecision(9);
    V prev;
    int id;
    float yaw,pitch;
    while(route>>id>>eye.x>>eye.y>>eye.z>>yaw>>pitch>>fov) {
        const float a=yaw*PI/180,b=pitch*PI/180;
        V f(sinf(a)*cosf(b),sinf(b),-cosf(a)*cosf(b));
        V right=f.cross(Y).unit(),up=right.cross(f);
        float depth=firstHit(eye,f,12);
        // Sample 26 radial directions at the lens and sweep the centre to the previous sample.
        float clearance=.3f;
        for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++){
            if(x||y||z) clearance=min(clearance,firstHit(eye,V(x,y,z).unit(),.3f));
        }
        bool crossed=false;
        if(id && (eye-prev).len()>1.e-6f) {
            V travel=eye-prev;
            RTCRay segment=ray(prev,travel.unit(),travel.len());
            segment.tnear=0.f;
            rtcOccluded1(world,&segment);
            crossed=segment.tfar<0;
        }
        prev=eye;
        // Probe a 16:9 framing grid. These rays cannot prove full visibility.
        float nearDepth=12,scale=tanf(fov*PI/360);
        for(int x=-8;x<=8;x++)for(int y=-4;y<=4;y++){
            V d=(f+(right*(x/8.f)+up*(y*9.f/64.f))*scale).unit();
            nearDepth=min(nearDepth,firstHit(eye,d,12));
        }
        cout<<id<<" "<<clearance<<" "<<depth<<" "<<nearDepth<<" "<<crossed<<"\n";
        if(stills){
            shift=0;exposure=.62;flags=0;target=eye+f*depth;
            string path="view-"+to_string(id)+".ppm";
            capture(960,3,path.c_str(),0);
        }
    }
    rtcReleaseScene(world);
    return route.eof()?0:5;
}
