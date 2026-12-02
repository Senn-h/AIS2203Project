#include "aisproject/Sensor.hpp"
#include <algorithm>

namespace aisproject {

    NoisySensor::NoisySensor(unsigned seed) : rng_(seed) {}

    Telemetry NoisySensor::read(const VehicleState& s) {
        Telemetry t;
        t.x       = s.x + positionNoise_(rng_);
        t.z       = s.z + positionNoise_(rng_);
        t.heading = s.heading + headingNoise_(rng_);
        t.speed   = std::max(0.0, s.speed + speedNoise_(rng_));   // a speed sensor never reads negative
        return t;
    }

}