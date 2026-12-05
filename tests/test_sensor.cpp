#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "aisproject/Sensor.hpp"

using namespace aisproject;
using Catch::Matchers::WithinAbs;

TEST_CASE("same seed gives the same readings") {
    const Road road = Road::procedural(7);
    const VehicleState s{1, 2, 0.5, 3};
    NoisySensor a(42), b(42);
    const Telemetry ta = a.read(s, road, {});
    const Telemetry tb = b.read(s, road, {});
    REQUIRE(ta.x == tb.x);
    REQUIRE(ta.speed == tb.speed);
    REQUIRE(ta.crossTrack == tb.crossTrack);
}

TEST_CASE("readings are noisy but average out to the true value") {
    const Road road = Road::procedural(7);
    const Pose2 p = road.start();
    const VehicleState s{p.x, p.z, p.heading, 3.0};    // on the centreline at 3 m/s
    NoisySensor sensor(1);

    double speedSum = 0, crossSum = 0;
    bool sawNoise = false;
    const int n = 5000;
    for (int i = 0; i < n; ++i) {
        const Telemetry t = sensor.read(s, road, {});
        speedSum += t.speed;
        crossSum += t.crossTrack;
        if (t.speed != 3.0) sawNoise = true;
    }
    REQUIRE(sawNoise);
    REQUIRE_THAT(speedSum / n, WithinAbs(3.0, 0.01));
    REQUIRE_THAT(crossSum / n, WithinAbs(0.0, 0.01));
}

TEST_CASE("a standing car never reads a negative speed") {
    const Road road = Road::procedural(7);
    NoisySensor sensor(3);
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(sensor.read(VehicleState{}, road, {}).speed >= 0.0);
    }
}