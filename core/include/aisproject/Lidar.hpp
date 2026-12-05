#pragma once
#include "aisproject/Obstacles.hpp"
#include <array>
#include <numbers>
#include <vector>

namespace aisproject {

    // Lidar: a fan of 61 rays from the car, 2° apart, from 60° right to 60° left
    // of where the car is pointing Each ray measures how far it gets
    // before it hits a barrel.
    // Rays are 2° apart so no barrel slips between two rays:
    //   gap between rays at 30 m = 30 · 2° (0.035 rad) = 1.05 m < barrel width 1.2 m
    //   wider spacing would see barrels later, e.g. 10° only from 6.9 m away
    inline constexpr int lidarRays = 61;
    inline constexpr std::array<double, lidarRays> lidarAngles = [] {
        std::array<double, lidarRays> a{};
        for (int i = 0; i < lidarRays; ++i) a[i] = (-60.0 + 2.0 * i) * std::numbers::pi / 180.0;
        return a;
    }();
    inline constexpr double lidarMaxRange = 30.0;   // [m] a ray that hits nothing reads this

    // Distance along one ray, starting at (x, z) and pointing in direction `angle`
    // (a heading, same convention as the car), to the nearest barrel it hits.
    // Returns maxRange if it hits nothing.
    double castRay(double x, double z, double angle, const std::vector<Obstacle>& obstacles,
                   double maxRange = lidarMaxRange);

}