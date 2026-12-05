#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "aisproject/Lidar.hpp"
#include "aisproject/Sensor.hpp"
#include <algorithm>

using namespace aisproject;
using Catch::Matchers::WithinAbs;

// The car at (0, 0) facing -z (heading 0). A barrel has radius 0.6.

TEST_CASE("a ray straight at a barrel stops at its surface") {
    const std::vector<Obstacle> barrels{{0.0, -10.0, 0.6}};          // 10 m straight ahead
    REQUIRE_THAT(castRay(0, 0, 0.0, barrels), WithinAbs(9.4, 1e-9));   // 10 − 0.6
}

TEST_CASE("a ray that misses, or a barrel behind, reads max range") {
    const std::vector<Obstacle> beside{{3.0, -10.0, 0.6}};
    const std::vector<Obstacle> behind{{0.0, 10.0, 0.6}};
    REQUIRE(castRay(0, 0, 0.0, beside) == lidarMaxRange);
    REQUIRE(castRay(0, 0, 0.0, behind) == lidarMaxRange);
}

TEST_CASE("a ray reports the nearest of two barrels") {
    const std::vector<Obstacle> barrels{{0.0, -20.0, 0.6}, {0.0, -8.0, 0.6}};
    REQUIRE_THAT(castRay(0, 0, 0.0, barrels), WithinAbs(7.4, 1e-9));
}

TEST_CASE("two rays see two different barrels: each ray reports its own, the nearest is the closer one") {
    const Road road = Road::procedural(7);
    const VehicleState car{0, 0, 0.0, 0.0}; // at the origin, facing -z
    NoisySensor sensor(1);

    // Barrel A: 20 m straight ahead (ray 30, 0°).
    // Barrel B: 10 m away, 30° to the left (ray 45). Left of -z is -x:
    //   direction (-sin 30°, -cos 30°) = (-0.5, -0.866), times 10 m.
    const std::vector<Obstacle> barrels{{0.0, -20.0, 0.6}, {-5.0, -8.660254, 0.6}};
    const Telemetry t = sensor.read(car, road, barrels);
    REQUIRE(t.ranges.size() == lidarRays);

    REQUIRE_THAT(t.ranges[30], WithinAbs(19.4, 0.15));      // ray 30 sees A (20 − 0.6)
    REQUIRE_THAT(t.ranges[45], WithinAbs(9.4, 0.15));       // ray 45 sees B (10 − 0.6)

    // The nearest reading is barrel B, on the ray at +30°.
    const auto nearest = std::min_element(t.ranges.begin(), t.ranges.end());
    const auto ray = static_cast<std::size_t>(nearest - t.ranges.begin());
    REQUIRE_THAT(*nearest, WithinAbs(9.4, 0.15));
    REQUIRE(ray == 45);
    REQUIRE_THAT(lidarAngles[ray], WithinAbs(30.0 * std::numbers::pi / 180.0, 1e-9));
}