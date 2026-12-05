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