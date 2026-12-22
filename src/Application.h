/**
 * @file Application.h
 * @brief Declares the Application class that runs the main loop.
 */

#pragma once

#include "Renderer.h"
#include "Window.h"

/**
 * @brief Runs the main loop, reading rotation input and drawing each frame.
 *
 * The left arrow key turns the triangle counter-clockwise. The right arrow key
 * turns it clockwise. Holding both keys stops rotation. Rotation pauses when
 * the window is not focused.
 */
class Application
{
public:
    /**
     * @brief Runs the frame loop until the window closes.
     * @return Zero after the window closes.
     */
    int run();

private:
    /// Window that provides events, input state, and drawing calls.
    Window window_;

    /// Renderer that draws and rotates the triangle.
    Renderer renderer_;
};
