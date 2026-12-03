#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "aisproject/Sensor.hpp"

using namespace aisproject;
using Catch::Matchers::WithinAbs;

TEST_CASE("same seed gives the same readings") {
    const VehicleState s{1, 2, 0.5, 3};
    NoisySensor a(42), b(42);
    const Telemetry ta = a.read(s);
    const Telemetry tb = b.read(s);
    REQUIRE(ta.x == tb.x);
    REQUIRE(ta.z == tb.z);
    REQUIRE(ta.speed == tb.speed);
}

TEST_CASE("readings are noisy but average out to the true value") {
    const VehicleState s{1, 2, 0.5, 3.0};
    NoisySensor sensor(1);

    double speedSum = 0, xSum = 0;
    bool sawNoise = false;
    const int n = 5000;
    for (int i = 0; i < n; ++i) {
        const Telemetry t = sensor.read(s);
        speedSum += t.speed;
        xSum += t.x;
        if (t.speed != 3.0) sawNoise = true;
    }
    REQUIRE(sawNoise);
    REQUIRE_THAT(speedSum / n, WithinAbs(3.0, 0.01));
    REQUIRE_THAT(xSum / n, WithinAbs(1.0, 0.01));
}

TEST_CASE("a standing car never reads a negative speed") {
    NoisySensor sensor(3);
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(sensor.read(VehicleState{}).speed >= 0.0);
    }
}