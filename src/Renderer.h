/**
 * @file Renderer.h
 * @brief Declares the Renderer class that draws the triangle.
 */

#pragma once

#include <SFML/Graphics.hpp>

class Window;

/**
 * @brief Draws the rotating triangle.
 *
 * The renderer owns the triangle vertices, their colors, and the current
 * rotation angle. Drawing keeps the triangle centered and scales it in
 * proportion to the window size.
 */
class Renderer
{
public:
    /**
     * @brief Creates the triangle and sets its vertex colors.
     */
    Renderer();

    /**
     * @brief Turns the triangle by a given angle.
     * @param deltaRadians Rotation change in radians. Positive values turn
     *        counter-clockwise.
     */
    void rotate(float deltaRadians);

    /**
     * @brief Places, clears, draws, and displays the triangle.
     * @param window Window used for clearing and drawing.
     */
    void draw(Window& window);

private:
    /// Triangle vertices with fixed colors. Positions are set on each draw.
    sf::VertexArray triangle_;

    /// Current rotation angle in radians, in the range [0, 2*pi).
    float rotationRadians_ = 0.0F;
};
