#pragma once
#include "aisproject/Mailbox.hpp"
#include "aisproject/Vehicle.hpp"
#include "aisproject/Messages.hpp"
#include "aisproject/Road.hpp"
#include "aisproject/Obstacles.hpp"
#include <simple_socket/TCPSocket.hpp>
#include <stop_token>
#include <chrono>

// A command plus the time it arrived, so the render loop can tell if it is stale.
struct ReceivedCommand {
    aisproject::Command cmd;
    std::chrono::steady_clock::time_point at;
};

void runNetwork(std::stop_token stop, simple_socket::TCPServer& server,
                const aisproject::Mailbox<aisproject::VehicleState>& stateIn,
                aisproject::Mailbox<ReceivedCommand>& cmdOut,
                const aisproject::Road& road,
                const std::vector<aisproject::Obstacle>& obstacles);
