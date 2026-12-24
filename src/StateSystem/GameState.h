#pragma once

#include "BaseState.h"
#include "World.h"

#include <SFML/Graphics.hpp>

class GameState : public State
{
public:
	GameState(StateStack& stack, Context context);
	virtual ~GameState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	// Checks if the new room has a boss. Call it every time a room is built.
	void checkForBoss();

	GUI::Container mGUI_Container;
	World mWorld;

	// Counts the time since the player died. The "you died" screen is pushed once it reaches YOU_DIED_SCREEN_DELAY.
	sf::Time mDeathTimer = sf::Time::Zero;
	// True once the "you died" screen is pushed, so it's only pushed once.
	bool mYouDiedPushed = false;
};
