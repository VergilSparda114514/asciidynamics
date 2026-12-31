#pragma once

#include "Point.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

#include <vector>
#include <unordered_map>
#include <functional>

class Simulator
{
public:
    Simulator() = default;
    Simulator(const std::vector<Point>& points) : m_Points(points), m_NewPoints(points) {}
    
    void Update(float timeStep);
    void AddPoint(const Point& point);

    const std::vector<Point>& GetPoints() const { return m_Points; }
private:
    std::vector<Point> m_Points{};
    std::vector<Point> m_NewPoints{};
    
    std::unordered_map<glm::ivec2, std::vector<std::reference_wrapper<const Point>>> m_PointsGrid{};
};