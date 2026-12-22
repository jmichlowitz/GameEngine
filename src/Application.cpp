/**
 * @file Application.cpp
 * @brief Implements the Application class.
 */

#include "Application.h"

#include <algorithm>

namespace
{
/// Rotation speed in radians per second while an arrow key is held.
constexpr float rotationSpeed = 2.5F;

/// Largest frame time in seconds, used to prevent large rotation jumps.
constexpr float maximumFrameTime = 0.1F;
}

/// @copydoc Application::run()
int Application::run()
{
    sf::Clock frameClock;

    while (window_.isOpen()) {
        window_.processEvents();
        if (!window_.isOpen()) {
            break;
        }

        const float deltaSeconds =
            std::min(frameClock.restart().asSeconds(), maximumFrameTime);
        const bool leftPressed =
            window_.isKeyPressed(sf::Keyboard::Key::Left);
        const bool rightPressed =
            window_.isKeyPressed(sf::Keyboard::Key::Right);
        const int direction =
            static_cast<int>(leftPressed) - static_cast<int>(rightPressed);

        if (direction != 0) {
            renderer_.rotate(
                static_cast<float>(direction) * rotationSpeed * deltaSeconds);
        }

        renderer_.draw(window_);
    }

    return 0;
}
