#include "Scene.hpp"

using namespace threepp;

SimScene createScene(float aspect) {
    SimScene s;
    s.scene = Scene::create();
    s.scene->background = Color::aliceblue;

    s.camera = PerspectiveCamera::create(75, aspect, 0.1f, 1000.f);
    s.camera->position.set(0, 8, 12);
    s.camera->lookAt({0, 0, 0});

    auto groundMat = MeshBasicMaterial::create();
    groundMat->color = Color::gray;
    auto ground = Mesh::create(PlaneGeometry::create(100, 100), groundMat);
    ground->rotation.x = -math::PI / 2;
    s.scene->add(ground);

    auto carMat = MeshBasicMaterial::create();
    carMat->color = Color::red;
    s.car = Mesh::create(BoxGeometry::create(1, 0.5, 2), carMat);
    s.car->position.y = 0.25;
    s.scene->add(s.car);

    return s;
}