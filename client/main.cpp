#include "aisproject/Framing.hpp"
#include "aisproject/Messages.hpp"
#include "aisproject/Lidar.hpp"
#include "aisproject/Vehicle.hpp"
#include <simple_socket/TCPSocket.hpp>
#include <iostream>
#include <string>
#include <numbers>
#include <algorithm>
#include <cmath>

using namespace aisproject;

int main(int argc, char** argv) {
    const std::string host = argc > 1 ? argv[1] : "127.0.0.1"; // connect to localhost
    const std::uint16_t port = 9000;

    simple_socket::TCPClientContext ctx;
    auto conn = ctx.connect(host, port); // open TCP connection
    if (!conn) { std::cerr << "no simulator on " << host << ":" << port << "\n"; return 1; }

    double laneOffset = 0.0;   // [m] where across the road we aim 0 middle, + left, - right
    double integral = 0.0;     // [m·s] lane error added up over time (the I in the PI controller)
    int side = 0;              // which side we pass the next barrel on: +1 left, -1 right, 0 = not chosen yet

    while (auto msg = readMessage(*conn)) {
        try {
            auto t = nlohmann::json::parse(msg->begin(), msg->end()).get<Telemetry>(); // Bytes to data

            constexpr double half = 2.0;          // [m] centre to road edge
            constexpr double barrel = 0.6;        // [m] barrel radius
            constexpr double room = 0.5;          // [m] space between the car and a barrel
            constexpr double shoulder = 1.0;      // [m] how far the car may go past the road edge
            const double needed = carWidth + 2 * room;   // road width needed to pass on the road itself

            double target = 0.0;
            double gapWidth = 2 * half;
            double gapDistance = 0.0;
            bool barrelAhead = false;
            for (const auto& o : t.obstacles) {   // nearest first
                if (o.distance < -(carLength / 2 + barrel + 0.2) || o.distance > 12.0) continue;   // passed, or far away
                barrelAhead = true;
                const double leftGap  = half - (o.offset + barrel);      // free road left of the barrel
                const double rightGap = (o.offset - barrel) + half;      // free road right of it

                // Which side to pass on.
                if (o.distance < 8.0)
                    side = t.crossTrack >= o.offset ? +1 : -1;          // close the side we're already on
                else if (side == 0 || (side > 0 ? rightGap > leftGap + 0.3 : leftGap > rightGap + 0.3))
                    side = leftGap >= rightGap ? +1 : -1;               // far the wider gap, without flip-flopping
                gapWidth = side > 0 ? leftGap : rightGap;
                gapDistance = o.distance;

                if (gapWidth >= needed) {
                    // Enough road: drive in the middle of the gap and stay on the road.
                    target = side > 0 ? (o.offset + barrel + half) / 2 : (o.offset - barrel - half) / 2;
                    target = std::clamp(target, -(half - carWidth / 2), half - carWidth / 2);
                } else {
                    // Not enough road: keep `room` from the barrel, even if that means leaving the road.
                    const double beside = barrel + room + carWidth / 2;
                    target = side > 0 ? o.offset + beside : o.offset - beside;
                    target = std::clamp(target, -(half + shoulder), half + shoulder);
                }
                break;
            }
            if (!barrelAhead) side = 0;                                  // free to choose for the next barrel
            laneOffset += std::clamp(target - laneOffset, -0.1, 0.1);    // move over gradually (2 m/s sideways)

            const double error = t.crossTrack - laneOffset;              // how far we are from where we want to be
            integral = std::clamp(integral + error * 0.05, -1.0, 1.0);   // 0.05 s per message limited
            const double steering = std::clamp(-0.8 * error - 0.3 * integral - 1.5 * t.headingErr, -1.0, 1.0);

            double desired = 12.0;   // cruising speed
            if (gapWidth < 2.0)     // squeezing past: slow down
                desired = std::min(desired, std::sqrt(3.5 * 3.5 + 2.0 * 4.0 * std::max(0.0, gapDistance - 2.0)));

            // slow down for a barrel ahead that we are not yet far enough to the side of.
            const double halfBody = carWidth / 2 * std::cos(t.headingErr) + carLength / 2 * std::abs(std::sin(t.headingErr));
            for (const auto& o : t.obstacles) {
                if (o.distance <= 0.0) continue;                                       // beside or behind us
                if (std::abs(o.offset - t.crossTrack) >= barrel + halfBody + 0.15) continue;   // clear of it
                const double safe = std::sqrt(2.0 * 3.0 * std::max(0.0, o.distance - 3.0));  // can still stop 3 m short
                desired = std::min(desired, std::max(safe, 1.0));                      // but keep rolling, only a moving car can steer
            }

            for (std::size_t i = 0; i < t.ranges.size(); ++i) {
                const double ahead = t.ranges[i] * std::cos(lidarAngles[i]);
                const double left  = t.ranges[i] * std::sin(lidarAngles[i]);
                if (ahead > 0 && ahead < carLength / 2 + 0.8 && std::abs(left) < carWidth / 2 + 0.05) {
                    // edge forward so the turn carries the nose
                    const bool turningAway = left * steering < 0 && std::abs(left) > 0.15;
                    desired = std::min(desired, turningAway ? 0.5 : 0.0);
                }
            }

            const double throttle = std::clamp(4.0 * (desired - t.speed), -4.0, 1.0);
            const Command cmd{throttle, steering};

            std::cout << "speed=" << t.speed << "  desired=" << desired << "  crossTrack=" << t.crossTrack
                      << "  aimFor=" << laneOffset << "  barrelsSeen=" << t.obstacles.size() << "\n";

            const std::string text = nlohmann::json(cmd).dump();
            if (!sendMessage(*conn, {text.begin(), text.end()})) break;
        } catch (const nlohmann::json::exception& e) {
            std::cerr << "bad message: " << e.what() << "\n";
        }
    }
    std::cout << "simulator closed the connection\n";
}