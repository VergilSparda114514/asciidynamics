#include "Simulator.h"
#include "glm/ext/vector_int2.hpp"

#include <iterator>
#include <thread>
#include <type_traits>

static constexpr float g_Gravity = 1.0f;
static constexpr float g_Pressure = 4.0f;
static constexpr float g_Viscosity = 8.0f;

static constexpr std::array<glm::ivec2, 9> g_Adjacents = 
{
    glm::ivec2{ -1, -1 },
    glm::ivec2{  0, -1 },
    glm::ivec2{  1, -1 },
    glm::ivec2{ -1,  0 },
    glm::ivec2{  0,  0 },
    glm::ivec2{  1,  0 },
    glm::ivec2{ -1,  1 },
    glm::ivec2{  0,  1 },
    glm::ivec2{  1,  1 },
};

template <class RandomAccessIterator, class Fn>
requires std::is_copy_constructible_v<Fn> && std::invocable<Fn, std::iter_reference_t<RandomAccessIterator>>
static void ScheduleParallel(RandomAccessIterator first, RandomAccessIterator last, Fn fn)
{
    size_t size = std::distance(first, last);

    if (size == 0)
    {
        return;
    }

    size_t groupCount = std::min(size, static_cast<size_t>(std::thread::hardware_concurrency()));
    size_t groupSize = size / groupCount;
    
    std::vector<std::jthread> threads(groupCount - 1);

    auto job = [fn](RandomAccessIterator first, RandomAccessIterator last)
    {
        for (RandomAccessIterator it = first; it != last; it++)
        {
            fn(*it);
        }
    };

    for (size_t i = 0; i < threads.size(); i++)
    {
        threads[i] = std::jthread { job, first + i * groupSize, first + (i + 1) * groupSize };
    }

    job(first + threads.size() * groupSize, last);
}

void Simulator::Update(float timeStep)
{
    m_PointsGrid.clear();
    
    for (const Point& point : m_Points)
    {
        m_PointsGrid[point.Position].emplace_back(point);
    }

    ScheduleParallel(m_NewPoints.begin(), m_NewPoints.end(), [&](Point& point)
    {
        glm::ivec2 key = point.Position;

        point.Density = 0.0f;

        for (const glm::ivec2 adjacent : g_Adjacents)
        {
            try
            {
                for (const Point& p : m_PointsGrid.at(key + adjacent))
                {
                    float distance = glm::distance(p.Position, point.Position);

                    if (distance <= 2.0f)
                    {
                        point.Density += p.Weight / glm::pow(4.0f, distance);
                    }
                }
            } catch(...) {}
        }

        if (point.Kinematic)
        {
            return;
        }

        glm::vec2 gravity = glm::vec2{ 0.0f, 9.81f } * g_Gravity;
        glm::vec2 pressure{};
        glm::vec2 viscosity{};

        size_t numNeighbours = 1;

        for (const glm::ivec2& adjacent : g_Adjacents)
        {
            try
            {
                for (const Point& p : m_PointsGrid.at(key + adjacent))
                {
                    if (point.Position == p.Position)
                    {
                        continue;
                    }

                    glm::vec2 difference = p.Position - point.Position;
                    float distance = glm::length(difference);

                    if (distance <= 1.0f)
                    {
                        float d = point.Density + p.Density - 3.0f;
                        pressure -= glm::normalize(difference) * d * g_Pressure;
                        
                        if (!p.Kinematic)
                        {
                            numNeighbours++;
                            viscosity += (p.Velocity - point.Velocity) * g_Viscosity;
                        }
                    }
                }
            } catch(...) {}
        }

        if (numNeighbours)
        {
            viscosity /= static_cast<float>(numNeighbours);
        }

        point.Velocity += (gravity + pressure + viscosity) * 0.1f;
        point.Position += point.Velocity * timeStep;
    });
    
    m_Points = m_NewPoints;
}

void Simulator::AddPoint(const Point &point)
{
    m_Points.emplace_back(point);
    m_NewPoints.emplace_back(point);
}