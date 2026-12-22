/**
 * @file Application.cpp
 * @brief Implements the Application class.
 */

#include "Application.h"

#include <algorithm>

namespace
{
/// Largest frame time in seconds, used to prevent large motion jumps.
constexpr float maximumFrameTime = 0.1F;
}

/// @copydoc Application::Application()
Application::Application(IGame& game)
    : window_(),
      renderer_(window_),
      game_(game)
{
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

        game_.handleInput(window_.getInput());
        game_.update(deltaSeconds);
        game_.render(renderer_);
    }

    return 0;
}
