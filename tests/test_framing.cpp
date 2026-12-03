#include <catch2/catch_test_macros.hpp>
#include "aisproject/Framing.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace aisproject;

// An in-memory connection: what is written can be read back, at most
// maxChunk bytes per read() — like TCP splitting a message into pieces.
class FakeConnection : public simple_socket::SimpleConnection {
public:
    explicit FakeConnection(std::size_t maxChunk = 1'000'000) : maxChunk_(maxChunk) {}

    int read(uint8_t* buffer, size_t size) override {
        const std::size_t n = std::min({size, maxChunk_, data_.size() - pos_});
        std::copy_n(data_.begin() + static_cast<std::ptrdiff_t>(pos_), n, buffer);
        pos_ += n;
        return static_cast<int>(n);          // 0 = nothing left: "the peer hung up"
    }
    bool write(const uint8_t* data, size_t size) override {
        data_.insert(data_.end(), data, data + size);
        return true;
    }
    void close() override {}

    std::vector<Byte> data_;

private:
    std::size_t maxChunk_;
    std::size_t pos_ = 0;
};

static std::vector<Byte> bytes(const std::string& s) { return {s.begin(), s.end()}; }

TEST_CASE("a message comes back out exactly as it went in") {
    FakeConnection conn;
    REQUIRE(sendMessage(conn, bytes("hello")));
    const auto msg = readMessage(conn);
    REQUIRE(msg.has_value());
    REQUIRE(*msg == bytes("hello"));
}

TEST_CASE("the length prefix is 4 bytes, big-endian") {
    FakeConnection conn;
    sendMessage(conn, std::vector<Byte>(300, 'x'));        // 300 = 0x0000012C
    REQUIRE(conn.data_.size() == 4 + 300);
    REQUIRE(conn.data_[0] == 0x00);
    REQUIRE(conn.data_[1] == 0x00);
    REQUIRE(conn.data_[2] == 0x01);
    REQUIRE(conn.data_[3] == 0x2C);
}

TEST_CASE("two messages sent back to back are read separately") {
    FakeConnection conn;
    sendMessage(conn, bytes("ping"));
    sendMessage(conn, bytes("pong"));
    REQUIRE(*readMessage(conn) == bytes("ping"));
    REQUIRE(*readMessage(conn) == bytes("pong"));
}

TEST_CASE("a message larger than maxMessageSize is rejected, even if it all arrives") {
    FakeConnection conn;
    const std::uint32_t n = maxMessageSize + 1;
    conn.data_ = {Byte(n >> 24), Byte(n >> 16), Byte(n >> 8), Byte(n)};
    conn.data_.resize(4 + n, 'x');
    REQUIRE_FALSE(readMessage(conn).has_value());
}

TEST_CASE("a message cut off halfway ends the conversation") {
    FakeConnection conn;
    conn.data_ = {0x00, 0x00, 0x00, 0x0A, 'a', 'b', 'c'};  // promises 10 bytes, delivers 3
    REQUIRE_FALSE(readMessage(conn).has_value());
}