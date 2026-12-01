#pragma once
#include "aisproject/Messages.hpp"

namespace aisproject {

    struct VehicleState {
        double x = 0, z = 0;
        double heading = 0;
        double speed = 0;
    };

    void stepPhysics(VehicleState& s, const Command& c, double dt);

}