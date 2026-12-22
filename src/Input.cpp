/**
 * @file Input.cpp
 * @brief Implements the Input class.
 */

#include "Input.h"

/// @copydoc Input::setKeyPressed()
void Input::setKeyPressed(sf::Keyboard::Key key, bool pressed)
{
    if (pressed) {
        pressedKeys_.insert(key);
    } else {
        pressedKeys_.erase(key);
    }
}

/// @copydoc Input::clear()
void Input::clear()
{
    pressedKeys_.clear();
}

/// @copydoc Input::isEmpty()
bool Input::isEmpty() const
{
    return pressedKeys_.empty();
}

/// @copydoc Input::isKeyPressed()
bool Input::isKeyPressed(sf::Keyboard::Key key) const
{
    return pressedKeys_.find(key) != pressedKeys_.end();
}
