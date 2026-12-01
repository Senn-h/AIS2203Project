#pragma once
#include "aisproject/Mailbox.hpp"
#include "aisproject/Vehicle.hpp"
#include <simple_socket/TCPSocket.hpp>
#include <stop_token>

void runNetwork(std::stop_token stop, simple_socket::TCPServer& server,
                const aisproject::Mailbox<aisproject::VehicleState>& stateIn);