#pragma once
#include <nlohmann/json.hpp>

namespace aisproject {
    struct Telemetry {  // what gets sent over the network
        double x = 0, z = 0, heading = 0, speed = 0;
    };

    struct Command {
        double throttle = 0;
        double steering = 0;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Telemetry, x, z, heading, speed) // to_json/from_json
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Command, throttle, steering)
}