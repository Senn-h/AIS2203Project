#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "aisproject/Vehicle.hpp"
#include <numbers>

using namespace aisproject;
using Catch::Matchers::WithinAbs;

constexpr double dt = 1.0 / 240.0;

TEST_CASE("no command, no motion") {
    VehicleState s;
    stepPhysics(s, Command{}, dt);
    REQUIRE(s.x == 0.0);
    REQUIRE(s.z == 0.0);
    REQUIRE(s.speed == 0.0);
}

TEST_CASE("braking stops the car but never reverses it") {
    VehicleState s{0, 0, 0, 1.0};
    for (int i = 0; i < 240 * 5; ++i) stepPhysics(s, Command{-2.0, 0.0}, dt);
    REQUIRE(s.speed == 0.0);
}

TEST_CASE("heading stays within [-pi, pi] while driving circles") {
    VehicleState s{0, 0, 0, 3.0};
    for (int i = 0; i < 240 * 120; ++i) {                                   // 2 minutes of circles
        stepPhysics(s, Command{0.0, 0.2}, dt);
        REQUIRE(s.heading >= -std::numbers::pi);
        REQUIRE(s.heading <= std::numbers::pi);
    }
}