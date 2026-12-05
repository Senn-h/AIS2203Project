#include "aisproject/Lidar.hpp"
#include <cmath>

namespace aisproject {

    double castRay(double x, double z, double angle, const std::vector<Obstacle>& obstacles, double maxRange) {
        // The ray: start at (x, z) and go in direction d, the same "forward" as the car.
        //   point at distance t along the ray = (x, z) + t·d
        const double dx = -std::sin(angle);
        const double dz = -std::cos(angle);

        double nearest = maxRange;
        for (const auto& o : obstacles) {
            // Where does the ray enter this barrel's circle?
            // Solve |start + t·d − centre|² = radius²  →  t² + 2·b·t + c = 0
            const double ox = x - o.x; // from the barrel's centre to the start
            const double oz = z - o.z;
            const double b = ox * dx + oz * dz;
            const double c = ox * ox + oz * oz - o.radius * o.radius;

            const double disc = b * b - c;
            if (disc < 0) continue;                     // no solution, the ray misses it

            const double t = -b - std::sqrt(disc);      // the nearer solution, where it enters
            if (t >= 0 && t < nearest) nearest = t;     // t < 0 means it's behind the car
        }
        return nearest;
    }

}