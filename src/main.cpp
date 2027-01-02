#include <ftxui/ftxui.hpp>

#include "helpers/args.h"
#include "Renderer.h"
#include "Simulator.h"

#include <filesystem>
#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

int main(int argc, const char* argv[])
{
    args::push(argc, argv);

    std::filesystem::path filePath{};
    int width = 60;
    int height = 30;
    int fps = 30;
    bool border = true;
    
    for (int i = 0; i < argc; i++)
    {
        filePath = args::parse<std::filesystem::path>(argv[i], "--file=").value_or(filePath);
        width = args::parse<int>(argv[i], "-w=").value_or(width);
        height = args::parse<int>(argv[i], "-h=").value_or(height);
        fps = args::parse<int>(argv[i], "-fps=").value_or(fps);
        
        if (auto s = args::parse<std::string>(argv[i], "-brd="); s.has_value())
        {
            border = std::tolower((*s)[0]) == 'y';
        }
    }

    if (filePath.empty() || !std::filesystem::exists(filePath))
    {
        std::cerr << "Usage: asciidynamics --file=[path_to_existing_file]" << std::endl;
        return 1;
    }

    // Main program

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

    Renderer renderer{ width, height };
    Simulator simulator{};

    renderer.SetBorder(border);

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

            simulator.AddPoint({ .Position = glm::vec2{ x, y1 }, .Weight = kinematic ? 9.0f : 1.0f, .Kinematic = kinematic });
            simulator.AddPoint({ .Position = glm::vec2{ x, y2 }, .Weight = kinematic ? 9.0f : 1.0f, .Kinematic = kinematic });
        }

        i++;
    }

    in.close();

    float time = 0.0f;
    float lastTime = 0.0f;
    float deltaTime = 0.0f;
    float timeStep = 1.0f / fps;
    
    size_t frameCount = 0;

    using namespace std::chrono;

    time_point<steady_clock> start = steady_clock::now();

    while (true)
    {
        time_point<steady_clock> now = steady_clock::now();

        time = duration_cast<nanoseconds>(now - start).count() / static_cast<float>(nanoseconds::period::den);
        deltaTime = time - lastTime;
        lastTime = time;

        simulator.Update(deltaTime);
        renderer.Render(simulator.GetPoints());

        if (fps)
        {
            time_point<steady_clock> nextTime = start + duration_cast<nanoseconds>(duration<float>(++frameCount * timeStep));
            std::this_thread::sleep_until(nextTime);
        }
    }    
}