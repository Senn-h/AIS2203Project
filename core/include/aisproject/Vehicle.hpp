#pragma once
#include "aisproject/Messages.hpp"
#include "aisproject/Obstacles.hpp"

namespace aisproject {

    struct VehicleState {
        double x = 0, z = 0;
        double heading = 0;
        double speed = 0;
    };

    inline constexpr double carLength = 2.0;   // [m]
    inline constexpr double carWidth  = 1.0;   // [m]

    void stepPhysics(VehicleState& s, const Command& c, double dt);
    
    bool hits(const VehicleState& car, const Obstacle& o);

}