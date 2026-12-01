#pragma once

#include "BaseState.h"
#include "GUI_Container.h"

class PauseState : public State
{
public:
	PauseState(StateStack& stack, Context context);

	virtual bool processEvents(const std::optional<sf::Event> event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	sf::RectangleShape mBackground;
	GUI::Container mGUIContainer;
};
