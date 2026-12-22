/**
 * @file Window.h
 * @brief Declares the Window class that owns the SFML window.
 */

#pragma once

#include "Input.h"

#include <SFML/Graphics.hpp>

/**
 * @brief Owns the SFML window and handles events, focus, and the window view.
 *
 * The window opens at 960 by 540 pixels and limits drawing to 60 frames per
 * second. It updates generic device input from window events and resets the
 * view when the window is resized.
 */
class Window
{
public:
    /**
     * @brief Creates the window and sets its initial view.
     */
    Window();

    /**
     * @brief Handles all pending window events.
     *
     * Closes the window on a close event. Updates held keys on key events.
     * Clears held keys on a focus loss event. Rebuilds the view on a resize
     * event.
     */
    void processEvents();

    /**
     * @brief Reports whether the window is still open.
     * @return True if the window is open.
     */
    bool isOpen() const;

    /**
     * @brief Returns the current generic device input state.
     * @return Input state with the keys that are currently held.
     */
    const Input& getInput() const;

    /**
     * @brief Returns the current size of the window.
     * @return Window width and height in pixels.
     */
    sf::Vector2u getSize() const;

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

private:
    /**
     * @brief Sets the view to cover the full window in pixel coordinates.
     *
     * Does nothing when either window dimension is zero.
     */
    void updateView();

    /// SFML window used for events and drawing.
    sf::RenderWindow window_;

    /// Generic device input updated from window events.
    Input input_;
};
