#pragma once

#include "BaseState.h"

#include <SFML/Graphics.hpp>

// Base class for the states that use the menu background, like TitleState and MenuState.
// Draws the background and the GUI on top of it.
class MenuBackgroundState : public State
{
public:
	virtual ~MenuBackgroundState() = default;

	virtual void draw() override;

protected:
	MenuBackgroundState(StateStack& stack, Context context);

	GUI::Container mGUIContainer;

private:
	sf::Sprite mBackground;
};
