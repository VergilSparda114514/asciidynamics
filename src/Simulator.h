#pragma once

#include "Point.h"
#include <vector>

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
};