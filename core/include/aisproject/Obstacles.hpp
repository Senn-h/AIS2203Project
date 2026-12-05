#pragma once
#include "aisproject/Road.hpp"
#include <vector>

namespace aisproject {

    // A round obstacle (a barrel) standing on the road.
    struct Obstacle {
        double x = 0, z = 0;     // [m]
        double radius = 0.6;     // [m]
    };

    // Walks once around the road and drops a barrel every `minGap` to `maxGap`
    std::vector<Obstacle> placeObstacles(const Road& road, unsigned seed, int minGap = 40, int maxGap = 120);

}