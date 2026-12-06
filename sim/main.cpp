#include "Scene.hpp"
#include "aisproject/Mailbox.hpp"
#include "aisproject/Vehicle.hpp"
#include "NetworkServer.hpp"
#include "aisproject/Road.hpp"
#include "aisproject/Obstacles.hpp"
#include "KeyInput.hpp"
#include <thread>
#include <chrono>
#include <iostream>
#include <random>

using namespace threepp;
using namespace aisproject;

int main() {
    Canvas canvas{"Simulator"};
    GLRenderer renderer{canvas};
    const unsigned roadSeed = std::random_device{}();// changes every run for a different road

    std::mt19937 trackRng(roadSeed);
    const double radius   = std::uniform_real_distribution<double>(20.0, 40.0)(trackRng);
    const double wiggle   = std::uniform_real_distribution<double>(0.3, 0.7)(trackRng);
    const int    maxBumps = std::uniform_int_distribution<int>(4, 6)(trackRng);
    const int    points   = static_cast<int>(radius * 25); // more points on bigger tracks

    std::cout << "[sim] track: radius " << radius << " m, wiggle " << wiggle
              << ", maxBumps " << maxBumps << "\n";
    const Road road = Road::procedural(roadSeed, radius, 4.0, points, wiggle, maxBumps);

    std::cout << "[sim] road seed " << roadSeed << "\n";
    const std::vector<Obstacle> obstacles = placeObstacles(road, roadSeed);
    auto [scene, camera, car] = createScene(canvas.aspect(), road, obstacles);

    const Pose2 start = road.start();
    VehicleState state{start.x, start.z, start.heading, 0};
    Mailbox<VehicleState> stateOut;      // the network thread will read this
    Mailbox<ReceivedCommand> cmdIn;
    simple_socket::TCPServer server(9000); // starts the network thread

    std::jthread net([&server, &stateOut, &cmdIn, &road, &obstacles](std::stop_token stop) {   // declared last, joined first
        runNetwork(stop, server, stateOut, cmdIn, road, obstacles);
    });

    KeyInput keys;
    canvas.addKeyListener(keys);

    canvas.onWindowResize([&](const WindowSize& size) {
        camera->aspect = size.aspect();
        camera->updateProjectionMatrix();
        renderer.setSize(size);
    });

    const double dt = 1.0 / 240.0;
    double accumulator = 0.0;
    Clock clock;

    bool crashed = false;

    canvas.animate([&] {
        Command cmd;
        if (keys.mode() == Mode::Manual) {
            cmd = keys.manualCommand();
        } else {
            cmd = Command{-2.0, 0.0};       // no fresh command from the client, brake
            if (auto c = cmdIn.latest();
                c && std::chrono::steady_clock::now() - c->at < std::chrono::milliseconds(300)) {
                cmd = c->cmd;
            }
        }

        accumulator += clock.getDelta();
        while (accumulator >= dt) {
            if (!crashed) stepPhysics(state, cmd, dt);     // a crashed car doesn't move any more

            // did the car hit a barrel
            for (const auto& o : obstacles) {
                if (!crashed && hits(state, o)) {
                    crashed = true;
                    state.speed = 0;
                    if (auto* m = car->materialAs<MeshBasicMaterial>()) m->color = Color::black;   // show it
                    std::cout << "[sim] COLLISION with the barrel at (" << o.x << ", " << o.z << ")\n";
                }
            }
            accumulator -= dt;
        }
        stateOut.set(state);

        car->position.x = static_cast<float>(state.x);
        car->position.z = static_cast<float>(state.z);
        car->rotation.y = static_cast<float>(state.heading);

        camera->position.set(static_cast<float>(state.x), 18.0f, static_cast<float>(state.z) + 18.0f);
        renderer.render(*scene, *camera);
    });
}