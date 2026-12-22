#pragma once

#include "BaseState.h"
#include "GUI_Container.h"

#include <SFML/Graphics.hpp>

class PauseState : public State
{
public:
	PauseState(StateStack& stack, Context context);
	virtual ~PauseState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	sf::RectangleShape mBackground;
	GUI::Container mGUIContainer;
};
