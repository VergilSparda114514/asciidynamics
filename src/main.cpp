#include <ftxui/ftxui.hpp>

#include "helpers/args.h"
#include "Renderer.h"

#include <filesystem>
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <chrono>

static constexpr float g_Gravity = 1.0f;
static constexpr float g_Pressure = 4.0f;
static constexpr float g_Viscosity = 8.0f;

template <class RandomAccessIterator, class Fn>
static void ScheduleParallel(RandomAccessIterator first, RandomAccessIterator last, Fn&& fn)
{
    size_t size = std::distance(first, last);

    size_t hardwareConcurrency = std::thread::hardware_concurrency();
    size_t groupSize = size / hardwareConcurrency;
    
    std::vector<std::jthread> threads(hardwareConcurrency - 1);

    for (size_t i = 0; i < threads.size(); i++)
    {
        threads[i] = std::jthread{ fn, first + i * groupSize, first + (i + 1) * groupSize };
    }

    fn(first + threads.size() * groupSize, last);
}

int main(int argc, const char* argv[])
{
    args::push(argc, argv);

    std::filesystem::path filePath{};
    int width = 60;
    int height = 30;
    int fps = 30;
    bool complexShader = true;
    bool border = true;
    
    for (int i = 0; i < argc; i++)
    {
        filePath = args::parse<std::filesystem::path>(argv[i], "--file=").value_or(filePath);
        width = args::parse<int>(argv[i], "-w=").value_or(width);
        height = args::parse<int>(argv[i], "-h=").value_or(height);
        fps = args::parse<int>(argv[i], "-fps=").value_or(fps);
        
        if (auto s = args::parse<std::string>(argv[i], "-shd="); s.has_value())
        {
            complexShader = std::tolower((*s)[0]) == 'y';
        }
        
        if (auto s = args::parse<std::string>(argv[i], "-brd="); s.has_value())
        {
            border = std::tolower((*s)[0]) == 'y';
        }
    }

    if (filePath.empty() || !std::filesystem::exists(filePath))
    {
        std::cerr << "Usage: asciidynamics --file=[path_to_existing_file]" << std::endl;
    }

    // Main program

    std::vector<Point> points{};

    auto [twidth, theight] = ftxui::Terminal::Size();

    width = std::clamp(width, 0, twidth);
    height = std::clamp(height, 0, theight);
    fps = std::max(fps, 0);

    if (width == 0)
    {
        width = twidth;
    }

    if (height == 0)
    {
        height = theight;
    }

    Renderer renderer{ width, height, fps };

    std::ifstream in{ filePath };
    std::string str{};
    size_t i = 0;

    while (std::getline(in, str) && i < theight)
    {
        for (size_t j = 0; j < std::min(str.length(), static_cast<size_t>(twidth)); j++)
        {
            if (str[j] == ' ')
            {
                continue;
            }

            float x = j + 0.5f;
            float y1 = i + 0.25f;
            float y2 = i + 0.75f;
            bool kinematic = str[j] == '#';

            points.emplace_back(glm::vec2{ x, y1 }, glm::vec2{}, kinematic ? 9.0f : 1.0f, 0.0f, kinematic);
            points.emplace_back(glm::vec2{ x, y2 }, glm::vec2{}, kinematic ? 9.0f : 1.0f, 0.0f, kinematic);
        }

        i++;
    }

    in.close();

    std::vector<Point> newPoints = points;

    float time = 0.0f;
    float lastTime = 0.0f;
    float deltaTime = 0.0f;

    auto start = std::chrono::high_resolution_clock::now();

    while (true)
    {
        auto now = std::chrono::high_resolution_clock::now();

        time = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count() / static_cast<float>(std::chrono::milliseconds::period::den);
        deltaTime = time - lastTime;
        lastTime = time;

        ScheduleParallel(newPoints.begin(), newPoints.end(), [&](auto first, auto last)
        {
            for (auto it = first; it != last; it++)
            {
                Point& point = *it;

                point.Density = 0.0f;

                for (const Point& p : points)
                {
                    float distance = glm::distance(p.Position, point.Position);

                    if (distance <= 2.0f)
                    {
                        point.Density += p.Weight / glm::pow(4.0f, distance);
                    }
                }

                if (point.Kinematic)
                {
                    continue;
                }

                glm::vec2 gravity = glm::vec2{ 0.0f, 9.81f } * g_Gravity;
                glm::vec2 pressure{};
                glm::vec2 viscosity{};

                size_t numNeighbours = 1;

                for (const Point& p : points)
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

                if (numNeighbours)
                {
                    viscosity /= static_cast<float>(numNeighbours);
                }

                point.Velocity += (gravity + pressure + viscosity) * 0.1f;
                point.Position += point.Velocity * deltaTime;
            }
        });
        
        points = newPoints;

        renderer.Render(points);
    }
}