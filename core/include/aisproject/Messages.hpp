#pragma once
#include <nlohmann/json.hpp>
#include <vector>

namespace aisproject {
    struct Telemetry {  // what gets sent over the network
        double x = 0, z = 0;
        double heading = 0;
        double speed = 0;
        double crossTrack = 0;    // [m]   not driving on the centerline
        double headingErr = 0;    // [rad] pointing in the wrong direction
        std::vector<double> ranges;   // ← new: [m] lidar, one distance per ray, in the order of lidarAngles
    };

    struct Command {
        double throttle = 0;
        double steering = 0;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Telemetry, x, z, heading, speed, crossTrack, headingErr, ranges) // to_json/from_json
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Command, throttle, steering)
}