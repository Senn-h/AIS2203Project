#include "Scene.hpp"
#include "aisproject/Vehicle.hpp"
#include <cmath>

using namespace threepp;

SimScene createScene(float aspect, const aisproject::Road& road,
                     const std::vector<aisproject::Obstacle>& obstacles) {
    SimScene s;
    s.scene = Scene::create();
    s.scene->background = Color::aliceblue;

    s.camera = PerspectiveCamera::create(60, aspect, 0.1f, 1000.f);
    s.camera->position.set(0, 30, 30);
    s.camera->lookAt({0, 0, 0});

    auto groundMat = MeshBasicMaterial::create();
    groundMat->color = Color::gray;
    auto ground = Mesh::create(PlaneGeometry::create(150, 150), groundMat);
    ground->rotation.x = -math::PI / 2;
    s.scene->add(ground);

    auto roadMat = MeshBasicMaterial::create();
    roadMat->color = Color::darkslategray;
    const auto& pts = road.centreline();
    for (std::size_t i = 0; i < pts.size(); ++i) {
        const auto& a = pts[i]; // current & next point
        const auto& b = pts[(i + 1) % pts.size()]; // since road loops
        const double dx = b.x - a.x, dz = b.z - a.z; // dist from a to b
        const double len = std::sqrt(dx * dx + dz * dz); // straight line a to b

        auto seg = Mesh::create(BoxGeometry::create(static_cast<float>(road.width()), 0.02f,
                                                    static_cast<float>(len * 1.05)),   // overlap: no gaps
                                roadMat); // create boxes for the road
        seg->position.set(static_cast<float>((a.x + b.x) / 2), 0.01f,
                          static_cast<float>((a.z + b.z) / 2)); // place halfway between points
        seg->rotation.y = static_cast<float>(std::atan2(-dx, -dz)); // direction of the points
        s.scene->add(seg);
    }

    auto barrelMat = MeshBasicMaterial::create();
    barrelMat->color = Color::orange;
    for (const auto& o : obstacles) {                                 // one 1 m tall barrel each
        auto barrel = Mesh::create(CylinderGeometry::create(static_cast<float>(o.radius),
                                                            static_cast<float>(o.radius), 1.0f, 16),
                                   barrelMat);
        barrel->position.set(static_cast<float>(o.x), 0.5f, static_cast<float>(o.z));
        s.scene->add(barrel);
    }

    auto carMat = MeshBasicMaterial::create();
    carMat->color = Color::red;
    s.car = Mesh::create(BoxGeometry::create(aisproject::carWidth, 0.5, aisproject::carLength), carMat);
    s.car->position.y = 0.25;
    s.scene->add(s.car);

    return s;
}