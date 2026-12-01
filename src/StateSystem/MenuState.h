#pragma once

#include "BaseState.h"

class MenuState : public State
{
public:
	MenuState(StateStack& stack, Context context);

	virtual bool processEvents(const std::optional<sf::Event> event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	GUI::Container mGUIContainer;
	sf::Sprite mBackground;
};
