#pragma once

#include <ftxui/ftxui.hpp>

#include <glm/glm.hpp>

#include <vector>

#include "Point.h"

class Renderer
{
public:
    Renderer(int width = 80, int height = 40, int targetFPS = 30);

    void Render(const std::vector<Point>& points);

    void SetBorder(bool border);

    constexpr int Width() const { return m_Width; }
    constexpr int Height() const { return m_Height; }
private:
    int m_Width = 0;
    int m_Height = 0;
    int m_TargetFPS = 0;
    bool m_EnableBorder = true;

    ftxui::Screen m_Screen;
};