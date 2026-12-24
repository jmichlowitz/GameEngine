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
    updateView();
}

/// @copydoc Renderer::beginFrame()
void Renderer::beginFrame(sf::Color color)
{
    updateView();
    window_.window_.clear(color);
}

/// @copydoc Renderer::draw()
void Renderer::draw(const sf::Drawable& drawable)
{
    window_.window_.draw(drawable);
}

/// @copydoc Renderer::endFrame()
void Renderer::endFrame()
{
    window_.window_.display();
}

/// @copydoc Renderer::getSize()
sf::Vector2u Renderer::getSize() const
{
    return window_.window_.getSize();
}

/// @copydoc Renderer::updateView()
void Renderer::updateView()
{
    const sf::Vector2u size = window_.window_.getSize();
    if (size.x == 0U || size.y == 0U || size == viewSize_) {
        return;
    }

    viewSize_ = size;
    const sf::Vector2f viewSizeFloat(
        static_cast<float>(size.x), static_cast<float>(size.y));
    window_.window_.setView(
        sf::View(sf::FloatRect({0.0F, 0.0F}, viewSizeFloat)));
}
