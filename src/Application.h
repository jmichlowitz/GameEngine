/**
 * @file Application.h
 * @brief Declares the Application class that runs the main loop.
 */

#pragma once

#include "IGame.h"
#include "Renderer.h"
#include "Window.h"

/**
 * @brief Runs the main loop for a game object.
 *
 * The application owns the window and renderer. On each frame it handles the
 * current generic device input, updates the game with the frame time, and
 * lets the game draw itself. Input may be empty, but update still runs.
 */
class Application
{
public:
    /**
     * @brief Creates the application for a game.
     * @param game Game object that receives input and draws frames.
     */
    explicit Application(IGame& game);

    /**
     * @brief Runs the frame loop until the window closes.
     * @return Zero after the window closes.
     */
    int run();

private:
    /// Window that provides events and input state.
    Window window_;

    /// Renderer that draws frames to the window and manages its view.
    Renderer renderer_;

    /// Game object updated and drawn on each frame.
    IGame& game_;
};
