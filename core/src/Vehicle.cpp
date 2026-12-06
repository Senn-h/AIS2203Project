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

    bool hits(const VehicleState& car, const Obstacle& o) {
        // where is the barrel's centre seen from the car
        const double dx = o.x - car.x;
        const double dz = o.z - car.z;
        const double ahead = -std::sin(car.heading) * dx - std::cos(car.heading) * dz;   // car's forward (-sin, -cos)
        const double left  = -std::cos(car.heading) * dx + std::sin(car.heading) * dz;   // car's left    (-cos, +sin)

        // point of the car's body nearest to the barrel (clamped to the box).
        const double nearestAhead = std::clamp(ahead, -carLength / 2, carLength / 2);
        const double nearestLeft  = std::clamp(left, -carWidth / 2, carWidth / 2);

        // touch if that point is closer to the barrel's centre than its radius.
        return std::hypot(ahead - nearestAhead, left - nearestLeft) < o.radius;
    }

}