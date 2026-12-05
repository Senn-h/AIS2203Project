#include "NetworkServer.hpp"
#include "aisproject/Framing.hpp"
#include "aisproject/Messages.hpp"
#include "aisproject/Sensor.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace aisproject;

void runNetwork(std::stop_token stop, simple_socket::TCPServer& server,
                const Mailbox<VehicleState>& stateIn, Mailbox<ReceivedCommand>& cmdOut,
                const Road& road, const std::vector<Obstacle>& obstacles) {
    // request_stop() can't wake a blocked accept(), close the socket instead
    NoisySensor sensor;
    std::stop_callback unblock(stop, [&server] { server.close(); });

    while (!stop.stop_requested()) {
        std::unique_ptr<simple_socket::SimpleConnection> conn;
        try {
            conn = server.accept();                  // blocks until a client connects
        } catch (const std::exception&) {
            continue;
        }
        std::cout << "[net] client connected\n";

        auto next = std::chrono::steady_clock::now();
        while (!stop.stop_requested()) {             // send at 20 Hz
            if (auto s = stateIn.latest()) {
                const Telemetry t = sensor.read(*s, road, obstacles);
                const std::string text = nlohmann::json(t).dump();
                if (!sendMessage(*conn, {text.begin(), text.end()})) break;   // client left

                auto reply = readMessage(*conn);     // the client answers every state with one command
                if (!reply) break;  // client left
                try {
                    const auto cmd = nlohmann::json::parse(reply->begin(), reply->end()).get<Command>();
                    cmdOut.set({cmd, std::chrono::steady_clock::now()});
                } catch (const nlohmann::json::exception& e) {
                    std::cerr << "[net] bad command: " << e.what() << "\n";
                }
            }
            next += std::chrono::milliseconds(50);   // rolling deadline, no drift
            std::this_thread::sleep_until(next);
        }
        std::cout << "[net] client gone\n";
    }
}