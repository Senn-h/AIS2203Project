#include "aisproject/Vehicle.hpp"
#include <cmath>

namespace aisproject {

    void stepPhysics(VehicleState& s, const Command& c, double dt) {
        s.speed   += c.throttle * dt;
        s.heading += c.steering * s.speed * dt;
        s.x -= s.speed * std::sin(s.heading) * dt;
        s.z -= s.speed * std::cos(s.heading) * dt;
    }

}