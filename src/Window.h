/**
 * @file Window.h
 * @brief Declares the Window class that owns the SFML window.
 */

#pragma once

#include "Input.h"

#include <SFML/Graphics.hpp>

/**
 * @brief Owns the SFML window and handles events and focus.
 *
 * The window opens at 960 by 540 pixels and limits drawing to 60 frames per
 * second. It updates generic device input from window events. Renderer draws
 * to the window and manages its view.
 */
class Window
{
public:
    /**
     * @brief Creates the window.
     */
    Window();

    /**
     * @brief Handles all pending window events.
     *
     * Closes the window on a close event. Updates held keys on key events.
     * Clears held keys on a focus loss event.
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

private:
    friend class Renderer;

    /// SFML window used for events and drawing.
    sf::RenderWindow window_;

    /// Generic device input updated from window events.
    Input input_;
};
