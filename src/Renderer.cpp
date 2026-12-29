#include "Renderer.h"

#include <iostream>
#include <thread>
#include <chrono>

Renderer::Renderer(int width, int height, int targetFPS) :
    m_Width(width), m_Height(height), m_TargetFPS(targetFPS),
    m_Screen(ftxui::Screen::Create(ftxui::Dimension::Fixed(width), ftxui::Dimension::Fixed(height))) {}

static std::string g_Density = ".,-~:;=!*#$@";

void Renderer::Render(const std::vector<Point>& points)
{
    for (const Point& point : points)
    {
        int x = point.Position.x;
        int y = point.Position.y;

        size_t i = (g_Density.size() - 1) * glm::clamp(point.Density / 9.0f, 0.0f, 1.0f);

        ftxui::Cell cell{};
        cell.character = point.Kinematic ? "#" : std::string{ g_Density[i] };
        cell.foreground_color = point.Kinematic ? ftxui::Color::White : ftxui::Color{ 14, 135, 204 };

        m_Screen.CellAt(x, y) = cell;
    }

    std::cout << m_Screen.ResetPosition();

    if (m_EnableBorder)
    {
        ftxui::Element border = ftxui::hbox({
            ftxui::text("") | ftxui::border | ftxui::flex
        });

        ftxui::Render(m_Screen, border);
    }

    m_Screen.Print();

    for (size_t y = 0; y < Height(); y++)
    {
        for (size_t x = 0; x < Width(); x++)
        {
            m_Screen.CellAt(x, y) = ftxui::Cell{};
        }
    }

    if (m_TargetFPS > 0)
    {
        std::this_thread::sleep_for(std::chrono::nanoseconds(std::chrono::nanoseconds::period::den / m_TargetFPS));
    }
}

void Renderer::SetBorder(bool border)
{
    m_EnableBorder = border;
}