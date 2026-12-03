#include "aisproject/Vehicle.hpp"
#include <cmath>
#include <algorithm>
#include <numbers>

namespace aisproject {

    void stepPhysics(VehicleState& s, const Command& c, double dt) {
        s.speed = std::max(0.0, s.speed + c.throttle * dt);   // braking stops the car, never reverses it
        s.heading += c.steering * s.speed * dt;
        s.heading  = std::remainder(s.heading, 2 * std::numbers::pi);
        s.x -= s.speed * std::sin(s.heading) * dt;
        s.z -= s.speed * std::cos(s.heading) * dt;
    }

}