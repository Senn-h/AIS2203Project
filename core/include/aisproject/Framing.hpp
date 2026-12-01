#pragma once
#include <simple_socket/SimpleConnection.hpp>
#include <cstdint>
#include <optional>
#include <vector>

namespace aisproject {

    using Byte = std::uint8_t;
    constexpr std::uint32_t maxMessageSize = 1'000'000;

    // send length and payload in one write
    bool sendMessage(simple_socket::SimpleConnection& conn, const std::vector<Byte>& payload);
    // read length first. Optional because of late/bad data
    std::optional<std::vector<Byte>> readMessage(simple_socket::SimpleConnection& conn);

}