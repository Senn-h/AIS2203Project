cmake_minimum_required(VERSION 3.21)
project(aisproject CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
option(AISPROJECT_BUILD_TESTS "Build the unit tests" ON)

find_package(Threads REQUIRED)

find_package(OpenCV REQUIRED)
message(STATUS "OpenCV ${OpenCV_VERSION} found")

find_package(nlohmann_json CONFIG REQUIRED)

include(FetchContent)
set(THREEPP_BUILD_TESTS OFF)
set(THREEPP_BUILD_EXAMPLES OFF)
FetchContent_Declare(
        threepp
        GIT_REPOSITORY https://github.com/markaren/threepp.git
        GIT_TAG 2026-09-28
        GIT_SHALLOW TRUE
)

set(SIMPLE_SOCKET_BUILD_TESTS OFF)
set(SIMPLE_SOCKET_WITH_MQTT OFF)
set(SIMPLE_SOCKET_WITH_MODBUS OFF)
set(SIMPLE_SOCKET_WITH_WEBSOCKETS OFF)
set(SIMPLE_SOCKET_WITH_MEMORY OFF)
FetchContent_Declare(
        SimpleSocket
        GIT_REPOSITORY https://github.com/markaren/SimpleSocket.git
        GIT_TAG 5d3526387cf16d8545acb9388d414299f04f6055   # week 40 pinned commit
)

FetchContent_MakeAvailable(threepp SimpleSocket)

add_library(core
        core/src/Vehicle.cpp
        core/src/Framing.cpp
        core/src/Sensor.cpp
        core/src/Road.cpp
        core/src/Obstacles.cpp
        core/src/Lidar.cpp)
target_include_directories(core PUBLIC core/include)
target_compile_features(core PUBLIC cxx_std_20)
target_link_libraries(core PUBLIC nlohmann_json::nlohmann_json simple_socket)

add_executable(sim
        sim/main.cpp
        sim/Scene.cpp
        sim/NetworkServer.cpp)
target_link_libraries(sim PRIVATE core threepp::threepp Threads::Threads)

add_executable(client client/main.cpp)
target_link_libraries(client PRIVATE core Threads::Threads)

if(AISPROJECT_BUILD_TESTS)
    FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.5.2
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(tests
            tests/test_vehicle.cpp
            tests/test_sensor.cpp
            tests/test_messages.cpp
            tests/test_framing.cpp
            tests/test_mailbox.cpp
            tests/test_obstacles.cpp
            tests/test_lidar.cpp)
    target_link_libraries(tests PRIVATE core Catch2::Catch2WithMain Threads::Threads)

    enable_testing()
    add_test(NAME unit COMMAND tests)   # so ctest runs it
endif()