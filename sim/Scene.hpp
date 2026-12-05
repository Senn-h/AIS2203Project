#pragma once
#include "threepp/threepp.hpp"
#include "aisproject/Road.hpp"
#include "aisproject/Obstacles.hpp"

struct SimScene {
    std::shared_ptr<threepp::Scene> scene;
    std::shared_ptr<threepp::PerspectiveCamera> camera;
    std::shared_ptr<threepp::Mesh> car;
};

SimScene createScene(float aspect, const aisproject::Road& road,
                     const std::vector<aisproject::Obstacle>& obstacles);