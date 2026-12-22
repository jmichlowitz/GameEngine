#include <SFML/Graphics.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

namespace
{
constexpr std::array<sf::Vector2f, 3> triangleVertices{{
    {0.0F, 0.72F},
    {-0.68F, -0.55F},
    {0.68F, -0.55F},
}};

constexpr float triangleCenterX =
    (triangleVertices[0].x + triangleVertices[1].x + triangleVertices[2].x) / 3.0F;
constexpr float triangleCenterY =
    (triangleVertices[0].y + triangleVertices[1].y + triangleVertices[2].y) / 3.0F;

constexpr float rotationSpeed = 2.5F;
constexpr float fullRotation = 6.28318530718F;
constexpr float maximumFrameTime = 0.1F;
constexpr float referenceWidth = 960.0F;
constexpr float referenceHeight = 540.0F;

void updateWindowView(sf::RenderWindow& window)
{
    const sf::Vector2u size = window.getSize();
    if (size.x == 0U || size.y == 0U) {
        return;
    }

    const sf::Vector2f viewSize(
        static_cast<float>(size.x), static_cast<float>(size.y));
    window.setView(sf::View(sf::FloatRect({0.0F, 0.0F}, viewSize)));
}
}

/**
 * @brief Runs the SFML window, drawing the triangle and processing rotation input.
 * @return Zero after the window closes.
 */
int main()
{
    sf::RenderWindow window(sf::VideoMode({960U, 540U}), "Game Engine - SFML");
    window.setFramerateLimit(60);
    updateWindowView(window);

    sf::VertexArray triangle(sf::PrimitiveType::Triangles, triangleVertices.size());
    triangle[0].color = sf::Color(250, 140, 64);
    triangle[1].color = sf::Color(64, 184, 250);
    triangle[2].color = sf::Color(140, 230, 115);

    sf::Clock frameClock;
    float rotationRadians = 0.0F;
    bool windowHasFocus = true;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (event->is<sf::Event::FocusLost>()) {
                windowHasFocus = false;
            } else if (event->is<sf::Event::FocusGained>()) {
                windowHasFocus = true;
            } else if (event->is<sf::Event::Resized>()) {
                updateWindowView(window);
            }
        }

        if (!window.isOpen()) {
            break;
        }

        const float deltaSeconds = std::min(frameClock.restart().asSeconds(), maximumFrameTime);
        const bool leftPressed =
            windowHasFocus && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
        const bool rightPressed =
            windowHasFocus && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
        const int direction = static_cast<int>(leftPressed) - static_cast<int>(rightPressed);

        if (direction != 0) {
            rotationRadians = std::fmod(
                rotationRadians + static_cast<float>(direction) * rotationSpeed * deltaSeconds,
                fullRotation);
            if (rotationRadians < 0.0F) {
                rotationRadians += fullRotation;
            }
        }

        const sf::Vector2u windowSize = window.getSize();
        const float width = static_cast<float>(windowSize.x);
        const float height = static_cast<float>(windowSize.y);
        const float scale = std::min(width / referenceWidth, height / referenceHeight);
        const float halfWidth = referenceWidth * 0.5F * scale;
        const float halfHeight = referenceHeight * 0.5F * scale;
        const float cosine = std::cos(rotationRadians);
        const float sine = std::sin(rotationRadians);

        for (std::size_t index = 0; index < triangleVertices.size(); ++index) {
            const float relativeX = triangleVertices[index].x - triangleCenterX;
            const float relativeY = triangleVertices[index].y - triangleCenterY;
            const float rotatedX =
                cosine * relativeX - sine * relativeY;
            const float rotatedY =
                sine * relativeX + cosine * relativeY;

            // Convert normalized device coordinates to SFML's pixel coordinates,
            // centering the triangle and preserving the reference aspect ratio.
            triangle[index].position = {
                width * 0.5F + rotatedX * halfWidth,
                height * 0.5F - rotatedY * halfHeight,
            };
        }

        window.clear(sf::Color(20, 26, 36));
        window.draw(triangle);
        window.display();
    }

    return 0;
}
