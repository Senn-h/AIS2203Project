#include "aisproject/Framing.hpp"
#include <array>
// from week 40 slides

namespace aisproject {

    bool sendMessage(simple_socket::SimpleConnection& conn, const std::vector<Byte>& payload) {
        const auto n = static_cast<std::uint32_t>(payload.size());
        std::vector<Byte> frame{Byte(n >> 24), Byte(n >> 16), Byte(n >> 8), Byte(n)};
        frame.insert(frame.end(), payload.begin(), payload.end());
        return conn.write(frame);
    }

    std::optional<std::vector<Byte>> readMessage(simple_socket::SimpleConnection& conn) {
        std::array<Byte, 4> header{};
        if (!conn.readExact(header)) return std::nullopt;
        const std::uint32_t n = (std::uint32_t{header[0]} << 24) | (std::uint32_t{header[1]} << 16)
                              | (std::uint32_t{header[2]} << 8) | std::uint32_t{header[3]};
        if (n > maxMessageSize) return std::nullopt;
        std::vector<Byte> payload(n);
        if (!conn.readExact(payload)) return std::nullopt;
        return payload;
    }

}