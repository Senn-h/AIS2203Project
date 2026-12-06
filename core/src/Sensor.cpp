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

        // Object detector: every barrel from 1 m behind to 30 m ahead
        const double lap = road.length();
        for (const auto& o : obstacles) {
            const RoadError oe = road.errorAt(o.x, o.z, 0.0);
            double ahead = oe.station - e.station;                     // metres along the road
            if (ahead < -lap / 2) ahead += lap;                        // across the start line
            if (ahead > lap / 2) ahead -= lap;
            if (ahead > -1.0 && ahead < lidarMaxRange)
                t.obstacles.push_back({ahead + objectNoise_(rng_), oe.crossTrack + objectNoise_(rng_)});
        }
        std::sort(t.obstacles.begin(), t.obstacles.end(),
                  [](const DetectedObstacle& a, const DetectedObstacle& b) { return a.distance < b.distance; });

        return t;
    }

}