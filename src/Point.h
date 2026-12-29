#pragma once

#include <glm/glm.hpp>

struct Point
{
    glm::vec2 Position{};
    glm::vec2 Velocity{};

    float Weight = 1.0f;
    float Density = 0.0f;
    bool Kinematic = false;
};