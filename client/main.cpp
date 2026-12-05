#include "aisproject/Framing.hpp"
#include "aisproject/Messages.hpp"
#include "aisproject/Lidar.hpp"
#include <simple_socket/TCPSocket.hpp>
#include <iostream>
#include <string>
#include <algorithm>
#include <numbers>

using namespace aisproject;

int main(int argc, char** argv) {
    const std::string host = argc > 1 ? argv[1] : "127.0.0.1"; // connect to localhost
    const std::uint16_t port = 9000;

    simple_socket::TCPClientContext ctx;
    auto conn = ctx.connect(host, port); // open TCP connection
    if (!conn) { std::cerr << "no simulator on " << host << ":" << port << "\n"; return 1; }

    while (auto msg = readMessage(*conn)) {
        try {
            auto t = nlohmann::json::parse(msg->begin(), msg->end()).get<Telemetry>(); // Bytes to data

            // Which lidar sees nearest and how far
            std::size_t nearestRay = 0;
            for (std::size_t i = 1; i < t.ranges.size(); ++i)
                if (t.ranges[i] < t.ranges[nearestRay]) nearestRay = i;
            const bool seen = !t.ranges.empty() && t.ranges[nearestRay] < lidarMaxRange;

            std::cout << "speed=" << t.speed << "  crossTrack=" << t.crossTrack
                << "  headingErr=" << t.headingErr;
            if (seen)
                std::cout << "  barrel " << t.ranges[nearestRay] << " m away at "
                          << lidarAngles[nearestRay] * 180.0 / std::numbers::pi << " deg";   // pos means left
            std::cout << "\n";

            // Lane keeping: steer back toward the centreline, hold 8 m/s.
            const double steering = std::clamp(-0.3 * t.crossTrack - 1.0 * t.headingErr, -0.4, 0.4);
            const Command cmd{t.speed < 10.0 ? 1.0 : 0.0, steering};

            const std::string text = nlohmann::json(cmd).dump();
            if (!sendMessage(*conn, {text.begin(), text.end()})) break;
        } catch (const nlohmann::json::exception& e) {
            std::cerr << "bad message: " << e.what() << "\n";
        }
    }
    std::cout << "simulator closed the connection\n";
}