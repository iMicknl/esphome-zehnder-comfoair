#pragma once
#include <cmath>
namespace zehnder_comfoair_q {
inline float moisture(float t,float rh,bool dew) {
    if (!(rh>0 && rh<=100 && t>-80 && t<80)) return NAN;
    const float a=logf(rh/100)+17.62f*t/(243.12f+t);
    return dew ? 243.12f*a/(17.62f-a) : 216.7f*6.112f*expf(a)/(273.15f+t);
}
}
