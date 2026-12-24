/**
 * @file Window.cpp
 * @brief Implements the Window class.
 */

#include "Window.h"

#include <optional>

namespace
{
/// Initial width of the window in pixels.
constexpr unsigned int initialWidth = 960U;

/// Initial height of the window in pixels.
constexpr unsigned int initialHeight = 540U;

/// Maximum number of frames drawn per second.
constexpr unsigned int frameRateLimit = 60U;
}

/// @copydoc Window::Window()
Window::Window()
    : window_(sf::VideoMode({initialWidth, initialHeight}), "Game Engine - SFML"),
      input_()
{
    window_.setFramerateLimit(frameRateLimit);
}

/// @copydoc Window::processEvents()
void Window::processEvents()
{
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (event->is<sf::Event::FocusLost>()) {
            input_.clear();
        } else if (const auto* keyPressed =
                       event->getIf<sf::Event::KeyPressed>()) {
            input_.setKeyPressed(keyPressed->code, true);
        } else if (const auto* keyReleased =
                       event->getIf<sf::Event::KeyReleased>()) {
            input_.setKeyPressed(keyReleased->code, false);
        }
    }
}

/// @copydoc Window::isOpen()
bool Window::isOpen() const
{
    return window_.isOpen();
}

/// @copydoc Window::getInput()
const Input& Window::getInput() const
{
    return input_;
}
