#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace zehnder_comfoair_q {
// Start at a known counter boundary. Freeze after gaps until the next edge.
struct EnergyEstimate {
    int counter=-1;
    double fraction=0;
    uint32_t updated=0, measured=0;
    bool tracking=false, sampled=false;
    uint16_t watts=0;
    void sample(uint32_t now,uint16_t w) {
        if (sampled && now-measured>90000) tracking=false;
        if (tracking) fraction=std::min(0.999,fraction+watts*double(now-measured)/3600000000.0);
        sampled=true; measured=now; watts=w;
    }
    void sync(uint32_t now,uint16_t total) {
        if (counter>=0 && now-updated>150000) tracking=false;
        if (total!=counter) {
            tracking=counter>=0 && total==counter+1 && sampled && now-measured<=90000;
            fraction=0;
            if(tracking) measured=now;
            counter=total;
        }
        updated=now;
    }
    float value(uint32_t now) {
        if (!sampled || counter<0 || now-updated>150000 || now-measured>90000) {
            tracking=false;
            return NAN;
        }
        return std::min(float(counter+fraction),std::nextafter(float(counter+1),float(counter)));
    }
};
}
