/**
 * @file Input.h
 * @brief Declares the Input class that holds generic device state.
 */

#pragma once

#include <SFML/Window/Keyboard.hpp>

#include <set>

/**
 * @brief Holds the generic device input state.
 *
 * The input stores raw device state, such as keys that are currently held.
 * It does not know about game actions. Each game decodes this state into the
 * actions it needs. When no device is active, the input is empty, which lets
 * a game handle frames that have no input.
 */
class Input
{
public:
    /**
     * @brief Sets whether a key is held.
     * @param key Key to update.
     * @param pressed True when the key is pressed, false when released.
     */
    void setKeyPressed(sf::Keyboard::Key key, bool pressed);

    /**
     * @brief Removes all held keys.
     */
    void clear();

    /**
     * @brief Reports whether the input has no held keys.
     * @return True when no key is held.
     */
    bool isEmpty() const;

    /**
     * @brief Checks whether a key is currently held.
     * @param key Key to check.
     * @return True if the key is held.
     */
    bool isKeyPressed(sf::Keyboard::Key key) const;

private:
    /// Keys that are currently held.
    std::set<sf::Keyboard::Key> pressedKeys_;
};
