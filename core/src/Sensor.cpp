#include "aisproject/Sensor.hpp"
#include "aisproject/Lidar.hpp"
#include <algorithm>

namespace aisproject {

    NoisySensor::NoisySensor(unsigned seed) : rng_(seed) {}

    Telemetry NoisySensor::read(const VehicleState& s, const Road& road,
                            const std::vector<Obstacle>& obstacles) {
        Telemetry t;
        t.x       = s.x + positionNoise_(rng_);
        t.z       = s.z + positionNoise_(rng_);
        t.heading = s.heading + headingNoise_(rng_);
        t.speed   = std::max(0.0, s.speed + speedNoise_(rng_));   // a speed sensor never reads negative
        
        const RoadError e = road.errorAt(s.x, s.z, s.heading);
        t.crossTrack = e.crossTrack + laneNoise_(rng_);
        t.headingErr = e.headingErr + laneAngleNoise_(rng_);

        // Lidar: cast every ray from the car's true position, relative to where it points.
        for (const double angle : lidarAngles) {
            const double d = castRay(s.x, s.z, s.heading + angle, obstacles);
            if (d >= lidarMaxRange) t.ranges.push_back(lidarMaxRange);              // nothing hit, no noise
            else t.ranges.push_back(std::clamp(d + lidarNoise_(rng_), 0.0, lidarMaxRange));
        }
        return t;
    }

}