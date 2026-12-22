/**
 * @file Renderer.cpp
 * @brief Implements the Renderer class.
 */

#include "Renderer.h"

#include "Window.h"

/// @copydoc Renderer::Renderer()
Renderer::Renderer(Window& window)
    : window_(window)
{
}

/// @copydoc Renderer::clear()
void Renderer::clear(sf::Color color)
{
    window_.clear(color);
}

/// @copydoc Renderer::draw()
void Renderer::draw(const sf::Drawable& drawable)
{
    window_.draw(drawable);
}

/// @copydoc Renderer::display()
void Renderer::display()
{
    window_.display();
}

/// @copydoc Renderer::getSize()
sf::Vector2u Renderer::getSize() const
{
    return window_.getSize();
}
