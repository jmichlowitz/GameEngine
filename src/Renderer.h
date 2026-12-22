/**
 * @file Renderer.h
 * @brief Declares the Renderer class that provides drawing calls for a game.
 */

#pragma once

#include <SFML/Graphics.hpp>

class Window;

/**
 * @brief Provides drawing calls on the application window.
 *
 * The renderer wraps the window's drawing operations so game code can clear,
 * draw, and display frames without handling window events.
 */
class Renderer
{
public:
    /**
     * @brief Creates a renderer that draws to a window.
     * @param window Window used for clearing and drawing.
     */
    explicit Renderer(Window& window);

    /**
     * @brief Clears the window with a solid color.
     * @param color Color used to fill the window.
     */
    void clear(sf::Color color);

    /**
     * @brief Draws a drawable object onto the window.
     * @param drawable Object to draw.
     */
    void draw(const sf::Drawable& drawable);

    /**
     * @brief Shows the content drawn since the last display call.
     */
    void display();

    /**
     * @brief Returns the current size of the window.
     * @return Window width and height in pixels.
     */
    sf::Vector2u getSize() const;

private:
    /// Window that receives the drawing calls.
    Window& window_;
};
