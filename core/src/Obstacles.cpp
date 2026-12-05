#include "aisproject/Obstacles.hpp"
#include <cmath>
#include <random>

namespace aisproject {

    std::vector<Obstacle> placeObstacles(const Road& road, unsigned seed, int minGap, int maxGap) {
        const auto& pts = road.centreline();
        const int n = static_cast<int>(pts.size());
        const double radius = 0.6;
        const double half = road.width() / 2.0;

        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> nextGap(minGap, maxGap); // how far to the next barrel
        std::uniform_real_distribution<double> across(-half, half); // where across the road

        std::vector<Obstacle> obstacles;
        for (int i = nextGap(rng); i <= n - minGap; i += nextGap(rng)) {
            const double offset = across(rng); // pos is left of

            const Point2& a = pts[static_cast<std::size_t>(i)];             // this point
            const Point2& b = pts[static_cast<std::size_t>((i + 1) % n)];   // the next point

            const double len = std::hypot(b.x - a.x, b.z - a.z);             // distance from a to b
            const double ux = (b.x - a.x) / len;                             // road direction (ux, uz),
            const double uz = (b.z - a.z) / len;                             // scaled to length 1

            // (uz, -ux) is the road direction turned 90° to the left, so it points across the road.
            //   offset > 0 to the left,  offset < 0 to the right.
            const double x = a.x + offset * uz;
            const double z = a.z - offset * ux;

            obstacles.push_back({x, z, radius});             // add the barrel
        }
        return obstacles;
    }

}