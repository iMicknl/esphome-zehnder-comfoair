#include "../components/zehnder_comfoair_q/energy_estimate.h"
#include <cassert>
int main() {
    zehnder_comfoair_q::EnergyEstimate e;
    assert(std::isnan(e.value(0)));
    e.sync(0,100); e.sample(0,600);
    e.sample(60000,600); assert(e.value(60000)==100);
    e.sync(60000,101); e.sample(120000,600);
    assert(std::abs(e.value(120000)-101.01)<0.0001);
    assert(std::isnan(e.value(250000)));
    e.sample(250000,500); e.sync(250000,101);
    assert(std::abs(e.value(250000)-101.01)<0.0001);
    e.sync(251000,0); assert(e.value(251000)==0);
}
