#include <catch2/catch_test_macros.hpp>
#include "aisproject/Obstacles.hpp"
#include <cmath>

using namespace aisproject;

TEST_CASE("same seed gives the same barrels") {
    const Road road = Road::procedural(7);
    const auto a = placeObstacles(road, 7);
    const auto b = placeObstacles(road, 7);

    REQUIRE(!a.empty());
    REQUIRE(a.size() == b.size());
    REQUIRE(a[0].x == b[0].x);
    REQUIRE(a[0].z == b[0].z);
}

TEST_CASE("barrels are at least half on the road and never block it") {
    const Road road = Road::procedural(7);

    for (const auto& o : placeObstacles(road, 7)) {
        const double offset = road.errorAt(o.x, o.z, 0.0).crossTrack;   // metres from the centre: + left, - right

        REQUIRE(std::abs(offset) <= 2.0);
        REQUIRE(2.0 + std::abs(offset) - o.radius >= 1.4);
    }
}

TEST_CASE("the road's station counts metres from the start") {
    const Road road = Road::procedural(7);
    const Pose2 p = road.start();
    REQUIRE(std::abs(road.errorAt(p.x, p.z, p.heading).station) < 1e-9);    // the start is at 0 m
    const auto& q = road.centreline()[100];
    const double s = road.errorAt(q.x, q.z, 0.0).station;
    REQUIRE(s > 0.0);
    REQUIRE(s < road.length());     // within one lap
}