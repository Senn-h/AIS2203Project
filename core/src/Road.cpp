#include "aisproject/Road.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <random>
#include <stdexcept>
#include <utility>

namespace aisproject {

namespace {

// only angles in 180° and -180°
double wrapAngle(double a) {
    while (a >  std::numbers::pi) a -= 2 * std::numbers::pi;
    while (a < -std::numbers::pi) a += 2 * std::numbers::pi;
    return a;
}
}

Road::Road(std::vector<Point2> centreline, double width)
    : pts_(std::move(centreline)), width_(width) {
    if (pts_.size() < 3) throw std::invalid_argument("Road needs at least 3 points");

    // distance along the road to every point
    cumulative_.push_back(0.0);
    for (std::size_t i = 0; i < pts_.size(); ++i) {
        const Point2& a = pts_[i];
        const Point2& b = pts_[(i + 1) % pts_.size()];
        cumulative_.push_back(cumulative_.back() + std::hypot(b.x - a.x, b.z - a.z));
    }
}

    Road Road::procedural(unsigned seed, double radius, double width, int n,
                          double wiggle, int maxBumps) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> phase(0.0, 2 * std::numbers::pi); // angle between 0 and 360°
    std::uniform_real_distribution<double> size(0.0, 1.0);

    // the road gets  affected for either 2, 3 or 4 bumps in the circle
    // the final road is a combination of these different circle combined
    // amp is the amplitude and the size, phi is where the bumps are in the circle
    // wiggle scales every bump
    std::vector<double> amp(maxBumps + 1), phi(maxBumps + 1);
    for (int k = 2; k <= maxBumps; ++k) {
        amp[k] = wiggle * size(rng) / k;
        phi[k] = phase(rng);
    }

    std::vector<Point2> p;
    p.reserve(n);
    for (int i = 0; i < n; ++i) {
        const double t = 2 * std::numbers::pi * i / n; // makes for a circle
        double r = radius;
        for (int k = 2; k <= maxBumps; ++k) {
            r += radius * amp[k] * std::sin(k * t + phi[k]);
        }
        r = std::max(r, 0.2 * radius); // never through the centre
        p.push_back({r * std::cos(t), -r * std::sin(t)}); // angle and distance into x and z
    }
    return Road(std::move(p), width);
}

// start on point 0, looking at point 1
Pose2 Road::start() const {
    const Point2& a = pts_[0];
    const Point2& b = pts_[1];
    return {a.x, a.z, std::atan2(-(b.x - a.x), -(b.z - a.z))};   // same formula as the road heading
}

RoadError Road::errorAt(double x, double z, double heading) const {
    double bestDist2 = std::numeric_limits<double>::max(); // smallest sqrd dist found
    RoadError best;

    for (std::size_t i = 0; i < pts_.size(); ++i) {
        const Point2& a = pts_[i];
        const Point2& b = pts_[(i + 1) % pts_.size()];
        const double dx = b.x - a.x, dz = b.z - a.z;
        const double len2 = dx * dx + dz * dz; // segment length^2

        double t = ((x - a.x) * dx + (z - a.z) * dz) / len2;
        t = std::clamp(t, 0.0, 1.0);
        const double px = a.x + t * dx, pz = a.z + t * dz; // closest point
        const double d2 = (x - px) * (x - px) + (z - pz) * (z - pz); // sqrd dist to closest point

        if (d2 < bestDist2) {
            bestDist2 = d2;
            const double len = std::sqrt(len2);
            const double ux = dx / len, uz = dz / len; // road dir scaled to length 1, car "left" = (uz, -ux)
            best.crossTrack = (x - px) * uz + (z - pz) * (-ux);
            const double roadHeading = std::atan2(-ux, -uz); // same heading as stepPhysics: forward = (-sin h, -cos h)
            best.headingErr = wrapAngle(heading - roadHeading);
            best.station = cumulative_[i] + t * len;          // metres along the road
        }
    }
    return best;
}

}