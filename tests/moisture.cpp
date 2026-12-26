#include "../components/zehnder_comfoair_q/moisture.h"
#include <cassert>
int main() {
    using zehnder_comfoair_q::moisture;
    assert(std::isnan(moisture(20,0,true)));
    assert(std::isnan(moisture(20,101,false)));
    assert(std::abs(moisture(20,50,false)-8.6)<0.1);
    assert(std::abs(moisture(20,50,true)-9.3)<0.1);
}
