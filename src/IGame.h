/**
 * @file IGame.h
 * @brief Declares the IGame interface for game logic and drawing.
 */

#pragma once

class Input;
class Renderer;

/**
 * @brief Interface for game logic and drawing.
 *
 * The application owns the window and renderer and calls these methods on
 * each frame. Input handling only reads device state and updates control
 * state. The update step always runs with the frame time, so animations and
 * other timed behavior continue without input.
 */
class IGame
{
public:
    /**
     * @brief Virtual destructor for derived game classes.
     */
    virtual ~IGame() = default;

    /**
     * @brief Reads the device input for this frame.
     * @param input Generic device input for this frame. It can be empty when
     *        no device is active.
     */
    virtual void handleInput(const Input& input) = 0;

    /**
     * @brief Advances the game state by one frame.
     *
     * This method is called every frame, even when there is no input. Use it
     * for animation and other behavior that depends on time.
     *
     * @param deltaSeconds Time since the last frame in seconds.
     */
    virtual void update(float deltaSeconds) = 0;

    /**
     * @brief Draws the current game frame.
     * @param renderer Renderer used to clear, draw, and display the frame.
     */
    virtual void render(Renderer& renderer) = 0;
};
