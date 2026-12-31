#pragma once

#include "BaseState.h"
#include "World.h"

#include <SFML/Graphics.hpp>

class GameState : public State
{
public:
	GameState(StateStack& stack, Context context);
	// Stops the sounds and the music of the game, even the paused ones.
	virtual ~GameState();

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	// Shows the boss bar once the boss has entered the view. Called every tick.
	void checkForBoss();

	// Opens the pause menu and pauses the sounds and the music of the game. They continue in the next update of this state.
	void pauseGame();

	GUI::Container mGUI_Container;
	World mWorld;

	// Pointer to the boss bar, so that it can be set invisible after boss dies.
	GUI::Bar* mBossBar = nullptr;
	// Pointer to the text that is only shown while the current room is cleared.
	GUI::Label* mRoomClearedLabel = nullptr;

	// Counts the time since the player died. The "You Died" screen is pushed once it reaches YOU_DIED_SCREEN_DELAY.
	sf::Time mDeathTimer = sf::Time::Zero;
	// Counts the time since the boss died. The boss bar becomes invisible once it reaches BOSS_BAR_INVISIBLE_DELAY.
	sf::Time mBossDeathTimer = sf::Time::Zero;
	// True once the "you died" screen is pushed, so it's only pushed once.
	bool mYouDiedPushed = false;
};
