#include "aisproject/Framing.hpp"
#include "aisproject/Messages.hpp"
#include <simple_socket/TCPSocket.hpp>
#include <iostream>
#include <string>
#include <algorithm>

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
            std::cout << "speed=" << t.speed << "  crossTrack=" << t.crossTrack
                      << "  headingErr=" << t.headingErr << "\n";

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