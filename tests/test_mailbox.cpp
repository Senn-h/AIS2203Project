#include <catch2/catch_test_macros.hpp>
#include "aisproject/Mailbox.hpp"

#include <thread>

using namespace aisproject;

TEST_CASE("an empty mailbox has nothing") {
    Mailbox<int> box;
    REQUIRE_FALSE(box.latest().has_value());
}

TEST_CASE("the newest value wins, and reading does not remove it") {
    Mailbox<int> box;
    box.set(1);
    box.set(2);
    REQUIRE(box.latest() == 2);
    REQUIRE(box.latest() == 2);
}

TEST_CASE("one writer thread, one reader thread: values only move forward") {
    Mailbox<int> box;
    constexpr int last = 100'000;

    std::jthread writer([&box] {
        for (int i = 1; i <= last; ++i) box.set(i);
    });

    int previous = 0;
    while (previous < last) {                 // reader: the main thread
        if (auto v = box.latest()) {
            REQUIRE(*v >= previous);          // never an older value after a newer one
            previous = *v;
        }
    }
    REQUIRE(previous == last);
}