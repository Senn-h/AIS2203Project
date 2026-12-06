#pragma once
#include "aisproject/Messages.hpp"
#include "aisproject/Vehicle.hpp"
#include "aisproject/Road.hpp"
#include "aisproject/Obstacles.hpp"
#include <random>

namespace aisproject {

    // Simulated sensor, reads true state and adds noise
    class NoisySensor {
    public:
        explicit NoisySensor(unsigned seed = std::random_device{}());
        Telemetry read(const VehicleState& s, const Road& road, const std::vector<Obstacle>& obstacles);

    private:
        std::mt19937 rng_;
        std::normal_distribution<double> positionNoise_{0.0, 0.10};   // [m]
        std::normal_distribution<double> headingNoise_{0.0, 0.01};    // [rad]
        std::normal_distribution<double> speedNoise_{0.0, 0.05};      // [m/s]
        std::normal_distribution<double> laneNoise_{0.0, 0.05};       // [m]
        std::normal_distribution<double> laneAngleNoise_{0.0, 0.01};  // [rad]
        std::normal_distribution<double> lidarNoise_{0.0, 0.03};      // [m]
        std::normal_distribution<double> objectNoise_{0.0, 0.05};     // [m]
    };

}