#include "Scene.hpp"
#include "aisproject/Mailbox.hpp"
#include "aisproject/Vehicle.hpp"
#include "NetworkServer.hpp"
#include <thread>

using namespace threepp;
using namespace aisproject;

int main() {
    Canvas canvas{"Simulator"};
    GLRenderer renderer{canvas};
    auto [scene, camera, car] = createScene(canvas.aspect());

    VehicleState state;
    Command cmd{0.5, 0.2};               // hard-coded for now; later keyboard / network
    Mailbox<VehicleState> stateOut;      // the network thread will read this

    simple_socket::TCPServer server(9000); // starts the network thread
    std::jthread net([&server, &stateOut](std::stop_token stop) {   // declared last, joined first
        runNetwork(stop, server, stateOut);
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