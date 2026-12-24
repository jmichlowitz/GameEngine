/**
 * @file Renderer.h
 * @brief Declares the Renderer class that provides drawing calls for a game.
 */

#pragma once

#include <SFML/Graphics.hpp>

class Window;

/**
 * @brief Draws frames to the application window.
 *
 * The renderer owns the window view and updates it when the window size
 * changes. Game code starts a frame with beginFrame, draws objects, and ends
 * the frame with endFrame.
 */
class Renderer
{
public:
    /**
     * @brief Creates a renderer that draws to a window and sets its view.
     * @param window Window used for clearing and drawing.
     */
    explicit Renderer(Window& window);

    /**
     * @brief Updates the view if needed, then clears the window.
     *
     * Call this at the start of each frame, before any draw calls.
     * @param color Color used to fill the window.
     */
    void beginFrame(sf::Color color);

    /**
     * @brief Draws a drawable object onto the window.
     * @param drawable Object to draw.
     */
    void draw(const sf::Drawable& drawable);

    /**
     * @brief Shows the content drawn since the last endFrame call.
     */
    void endFrame();

    /**
     * @brief Returns the current size of the window.
     * @return Window width and height in pixels.
     */
    sf::Vector2u getSize() const;

private:
    /**
     * @brief Sets the view to cover the full window in pixel coordinates.
     *
     * Does nothing when either window dimension is zero or the size has not
     * changed since the last update.
     */
    void updateView();

    /// Window that receives the drawing calls.
    Window& window_;

    /// Size in pixels used by the current view.
    sf::Vector2u viewSize_{0U, 0U};
};
