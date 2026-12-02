#include "Scene.hpp"
#include "aisproject/Mailbox.hpp"
#include "aisproject/Vehicle.hpp"
#include "NetworkServer.hpp"
#include <thread>
#include <chrono>

using namespace threepp;
using namespace aisproject;

int main() {
    Canvas canvas{"Simulator"};
    GLRenderer renderer{canvas};
    auto [scene, camera, car] = createScene(canvas.aspect());

    VehicleState state;
    Mailbox<VehicleState> stateOut;      // the network thread will read this
    Mailbox<ReceivedCommand> cmdIn;
    simple_socket::TCPServer server(9000); // starts the network thread

    std::jthread net([&server, &stateOut, &cmdIn](std::stop_token stop) {   // declared last, joined first
        runNetwork(stop, server, stateOut, cmdIn);
    });

    canvas.onWindowResize([&](const WindowSize& size) {
        camera->aspect = size.aspect();
        camera->updateProjectionMatrix();
        renderer.setSize(size);
    });

    const double dt = 1.0 / 240.0;
    double accumulator = 0.0;
    Clock clock;

    canvas.animate([&] {
        Command cmd{-2.0, 0.0}; // no command, brake
        if (auto c = cmdIn.latest();
            c && std::chrono::steady_clock::now() - c->at < std::chrono::milliseconds(300)) {
            cmd = c->cmd;                                              // use fresh command
        }

        accumulator += clock.getDelta();
        while (accumulator >= dt) {
            stepPhysics(state, cmd, dt);
            accumulator -= dt;
        }
        stateOut.set(state);

        car->position.x = static_cast<float>(state.x);
        car->position.z = static_cast<float>(state.z);
        car->rotation.y = static_cast<float>(state.heading);

        renderer.render(*scene, *camera);
    });
}