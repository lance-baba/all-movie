#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

// Rigid action-local vertex -> world point. No V09 headers or global state.
namespace motion951 {
struct Pose {
    double x, y, z, yaw, pitch, roll;
    template<class Point> Point apply(Point p) const {
        double a = p.x*cos(roll)-p.y*sin(roll), b = p.x*sin(roll)+p.y*cos(roll);
        double c = b*cos(pitch)-p.z*sin(pitch), d = b*sin(pitch)+p.z*cos(pitch);
        return Point(x+a*cos(yaw)+d*sin(yaw), y+c, z+d*cos(yaw)-a*sin(yaw));
    }
};
class Track {
    using Row = std::array<double,7>;
    std::vector<Row> keys;
public:
    explicit Track(const std::string& path) {
        std::ifstream f(path);
        std::string line;
        if (!getline(f,line) || line!="time,x,y,z,yaw,pitch,roll")
            throw std::runtime_error("invalid motion file");
        while (getline(f,line)) {
            std::istringstream in(line);
            Row row;
            for (int i=0;i<7;++i) {
                if ((i && in.get()!=',') || !(in>>row[i]) || !std::isfinite(row[i]))
                    throw std::runtime_error("invalid keyframe");
            }
            if (in.peek()!=EOF || (!keys.empty() && row[0]<=keys.back()[0]))
                throw std::runtime_error("invalid time series");
            keys.push_back(row);
        }
        if (keys.size()<2) throw std::runtime_error("empty track");
    }
    Pose at(double t) const {
        if (!std::isfinite(t)) throw std::runtime_error("invalid timestamp");
        auto end=std::upper_bound(keys.begin(),keys.end(),t,
            [](double s,const Row& r){return s<r[0];});
        if (end==keys.begin()) ++end;
        if (end==keys.end()) --end;
        const Row &b=*end, &a=*(end-1);
        double u=std::clamp((t-a[0])/(b[0]-a[0]),0.,1.);
        auto v=[&](int i){return a[i]+(b[i]-a[i])*u;};
        return {v(1),v(2),v(3),v(4),v(5),v(6)};
    }
};
}
