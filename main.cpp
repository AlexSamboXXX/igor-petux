#include <SFML/OpenGL.hpp>
#include <SFML/Window.hpp>

#include <array>
#include <chrono>
#include <cmath>
#include <ctime>
#include <optional>

namespace
{
constexpr float kPi = 3.14159265358979323846f;

float rad(float deg)
{
    return deg * (kPi / 180.0f);
}

void arc(float radius, float fromDeg, float toDeg, int segments)
{
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= segments; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(segments);
        const float a = rad(fromDeg + (toDeg - fromDeg) * t);
        glVertex2f(std::cos(a) * radius, std::sin(a) * radius);
    }
    glEnd();
}

void circle(float radius, int segments)
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i)
    {
        const float a = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(segments);
        glVertex2f(std::cos(a) * radius, std::sin(a) * radius);
    }
    glEnd();
}

void seg(bool on, float x1, float y1, float x2, float y2)
{
    if (!on)
        return;
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
}

void digit(int d, float cx, float cy, float s)
{
    static constexpr std::array<std::array<bool, 7>, 10> map = {{
        {{true, true, true, true, true, true, false}},   {{false, true, true, false, false, false, false}},
        {{true, true, false, true, true, false, true}},  {{true, true, true, true, false, false, true}},
        {{false, true, true, false, false, true, true}}, {{true, false, true, true, false, true, true}},
        {{true, false, true, true, true, true, true}},   {{true, true, true, false, false, false, false}},
        {{true, true, true, true, true, true, true}},    {{true, true, true, true, false, true, true}}
    }};
    const float w = 0.070f * s;
    const float h = 0.120f * s;
    const float l = cx - w * 0.5f;
    const float r = cx + w * 0.5f;
    const float t = cy + h * 0.5f;
    const float m = cy;
    const float b = cy - h * 0.5f;

    glBegin(GL_LINES);
    seg(map[d][0], l, t, r, t);
    seg(map[d][1], r, t, r, m);
    seg(map[d][2], r, m, r, b);
    seg(map[d][3], l, b, r, b);
    seg(map[d][4], l, m, l, b);
    seg(map[d][5], l, t, l, m);
    seg(map[d][6], l, m, r, m);
    glEnd();
}

void number(int n, float x, float y, float s)
{
    if (n < 10)
    {
        digit(n, x, y, s);
        return;
    }
    digit(n / 10, x - 0.05f * s, y, s);
    digit(n % 10, x + 0.05f * s, y, s);
}
} // namespace

int main()
{
    sf::ContextSettings settings;
    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 2;
    settings.minorVersion = 1;

    sf::Window window(sf::VideoMode(sf::Vector2u(920, 920)),
                      "Analog Clock - Minimal Neon Style",
                      sf::Style::Default,
                      sf::State::Windowed,
                      settings);
    window.setFramerateLimit(60);
    [[maybe_unused]] const bool active = window.setActive(true);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        const sf::Vector2u sz = window.getSize();
        const int m = static_cast<int>(std::min(sz.x, sz.y));
        glViewport((static_cast<int>(sz.x) - m) / 2, (static_cast<int>(sz.y) - m) / 2, m, m);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glClearColor(0.01f, 0.01f, 0.02f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Dark matte plate.
        glBegin(GL_TRIANGLE_FAN);
        glColor3f(0.06f, 0.06f, 0.08f);
        glVertex2f(0.0f, 0.0f);
        for (int i = 0; i <= 180; ++i)
        {
            const float a = 2.0f * kPi * static_cast<float>(i) / 180.0f;
            glVertex2f(std::cos(a) * 0.9f, std::sin(a) * 0.9f);
        }
        glEnd();

        // Broken neon rings - intentionally different style.
        glLineWidth(4.0f);
        glColor3f(0.15f, 0.95f, 0.85f);
        arc(0.90f, 8.0f, 132.0f, 120);
        arc(0.90f, 156.0f, 262.0f, 120);
        arc(0.90f, 284.0f, 354.0f, 120);

        glLineWidth(2.0f);
        glColor3f(0.95f, 0.35f, 0.7f);
        circle(0.82f, 180);

        // Dial ticks.
        glBegin(GL_LINES);
        for (int i = 0; i < 60; ++i)
        {
            const float a = rad(90.0f - i * 6.0f);
            const bool major = (i % 5) == 0;
            const float r1 = major ? 0.70f : 0.76f;
            const float r2 = 0.80f;
            if (major)
                glColor3f(0.95f, 0.95f, 1.0f);
            else
                glColor3f(0.45f, 0.5f, 0.6f);
            glVertex2f(std::cos(a) * r1, std::sin(a) * r1);
            glVertex2f(std::cos(a) * r2, std::sin(a) * r2);
        }
        glEnd();

        // Numbers by OpenGL primitives.
        glColor3f(0.85f, 0.9f, 1.0f);
        glLineWidth(1.8f);
        for (int n = 1; n <= 12; ++n)
        {
            const float a = rad(90.0f - n * 30.0f);
            number(n, std::cos(a) * 0.58f, std::sin(a) * 0.58f, 0.85f);
        }

        // Local time.
        const auto now = std::chrono::system_clock::now();
        const std::time_t tt = std::chrono::system_clock::to_time_t(now);
        std::tm tmNow {};
        localtime_s(&tmNow, &tt);
        const float sec = static_cast<float>(tmNow.tm_sec);
        const float min = static_cast<float>(tmNow.tm_min) + sec / 60.0f;
        const float hour = static_cast<float>(tmNow.tm_hour % 12) + min / 60.0f;

        const float aSec = rad(90.0f - sec * 6.0f);
        const float aMin = rad(90.0f - min * 6.0f);
        const float aHour = rad(90.0f - hour * 30.0f);

        // Geometric hands (triangles) for another visual identity.
        glBegin(GL_TRIANGLES);
        glColor3f(0.75f, 0.9f, 1.0f);
        glVertex2f(-std::sin(aHour) * 0.014f, std::cos(aHour) * 0.014f);
        glVertex2f(std::sin(aHour) * 0.014f, -std::cos(aHour) * 0.014f);
        glVertex2f(std::cos(aHour) * 0.40f, std::sin(aHour) * 0.40f);

        glColor3f(0.98f, 0.82f, 0.34f);
        glVertex2f(-std::sin(aMin) * 0.010f, std::cos(aMin) * 0.010f);
        glVertex2f(std::sin(aMin) * 0.010f, -std::cos(aMin) * 0.010f);
        glVertex2f(std::cos(aMin) * 0.60f, std::sin(aMin) * 0.60f);
        glEnd();

        // Second hand as thin neon line with rear tail.
        glLineWidth(2.0f);
        glColor3f(1.0f, 0.3f, 0.6f);
        glBegin(GL_LINES);
        glVertex2f(-std::cos(aSec) * 0.13f, -std::sin(aSec) * 0.13f);
        glVertex2f(std::cos(aSec) * 0.73f, std::sin(aSec) * 0.73f);
        glEnd();

        // Center marker.
        glPointSize(9.0f);
        glColor3f(1.0f, 0.95f, 0.75f);
        glBegin(GL_POINTS);
        glVertex2f(0.0f, 0.0f);
        glEnd();

        window.display();
    }

    return 0;
}
