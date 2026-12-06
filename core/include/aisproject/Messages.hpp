#pragma once
#include <nlohmann/json.hpp>
#include <vector>

namespace aisproject {
    // A barrel as a camera's object detector reports
    struct DetectedObstacle {
        double distance = 0;   // [m] how far along the road
        double offset = 0;     // [m] where across the road its centre is: + left, - right of the centreline
    };

    struct Telemetry {  // what gets sent over the network
        double x = 0, z = 0;
        double heading = 0;
        double speed = 0;
        double crossTrack = 0;    // [m]   not driving on the centerline
        double headingErr = 0;    // [rad] pointing in the wrong direction
        std::vector<double> ranges;   // [m] lidar, one distance per ray
        std::vector<DetectedObstacle> obstacles;   // barrels from 3 m behind to 30 m ahead
    };

    struct Command {
        double throttle = 0;
        double steering = 0;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DetectedObstacle, distance, offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Telemetry, x, z, heading, speed, crossTrack, headingErr, ranges, obstacles) // to_json/from_json
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Command, throttle, steering)
}