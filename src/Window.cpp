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
    updateView();
}

/// @copydoc Window::processEvents()
void Window::processEvents()
{
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (event->is<sf::Event::FocusLost>()) {
            input_.clear();
        } else if (event->is<sf::Event::Resized>()) {
            updateView();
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

/// @copydoc Window::getSize()
sf::Vector2u Window::getSize() const
{
    return window_.getSize();
}

/// @copydoc Window::clear()
void Window::clear(sf::Color color)
{
    window_.clear(color);
}

/// @copydoc Window::draw()
void Window::draw(const sf::Drawable& drawable)
{
    window_.draw(drawable);
}

/// @copydoc Window::display()
void Window::display()
{
    window_.display();
}

/// @copydoc Window::updateView()
void Window::updateView()
{
    const sf::Vector2u size = window_.getSize();
    if (size.x == 0U || size.y == 0U) {
        return;
    }

    const sf::Vector2f viewSize(
        static_cast<float>(size.x), static_cast<float>(size.y));
    window_.setView(sf::View(sf::FloatRect({0.0F, 0.0F}, viewSize)));
}
