#pragma once

#include "BaseState.h"

#include <SFML/Graphics.hpp>

// Base class for the states that are pushed on top of GameState, like PauseState and YouDiedState.
// Draws a semi-transparent background over the game and the GUI on top of it.
class OverlayState : public State
{
public:
	virtual ~OverlayState() = default;

	virtual void draw() override;

protected:
	OverlayState(StateStack& stack, Context context);

	GUI::Container mGUIContainer;

private:
	sf::RectangleShape mBackground;
};
