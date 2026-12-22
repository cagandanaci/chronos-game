#pragma once

#include "BaseState.h"

#include <SFML/Graphics.hpp>

class MenuState : public State
{
public:
	MenuState(StateStack& stack, Context context);
	virtual ~MenuState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	GUI::Container mGUIContainer;
	sf::Sprite mBackground;
};
