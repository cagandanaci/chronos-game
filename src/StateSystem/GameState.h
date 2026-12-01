#pragma once

#include "BaseState.h"
#include "World.h"

class GameState : public State
{
public:
	GameState(StateStack& stack, Context context);

	virtual bool processEvents(const std::optional<sf::Event> event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	GUI::Container mGUI_Container;
	World mWorld;
};
