#include <catch2/catch_test_macros.hpp>
#include "aisproject/Messages.hpp"

using namespace aisproject;
using nlohmann::json;

TEST_CASE("Telemetry survives a JSON round trip") {
    const Telemetry in{1.5, -2.25, 0.3, 4.0, -0.1, 0.05,
{12.5, 30.0}, {{8.0, -1.2}}};
    const std::string text = json(in).dump();
    const Telemetry out = json::parse(text).get<Telemetry>();
    REQUIRE(out.x == in.x);
    REQUIRE(out.z == in.z);
    REQUIRE(out.heading == in.heading);
    REQUIRE(out.speed == in.speed);
    REQUIRE(out.crossTrack == in.crossTrack);
    REQUIRE(out.headingErr == in.headingErr);
    REQUIRE(out.ranges == in.ranges);
    REQUIRE(out.obstacles.size() == 1);
    REQUIRE(out.obstacles[0].distance == 8.0);
    REQUIRE(out.obstacles[0].offset == -1.2);
}

TEST_CASE("Command survives a JSON round trip") {
    const Command out = json::parse(json(Command{1.0, -0.2}).dump()).get<Command>();
    REQUIRE(out.throttle == 1.0);
    REQUIRE(out.steering == -0.2);
}

TEST_CASE("invalid JSON is rejected") {
    REQUIRE_THROWS_AS(json::parse("{not json"), json::exception);
}