#pragma once

#include "BaseState.h"
#include "GUI_PopUp.h"

#include <memory>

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
	// Resets the save and starts the game.
	void startNewGame();
	// Asks the player if they want to lose their save. Blocks the menu until it's closed.
	void createNewGamePopUp();

	GUI::Container mGUIContainer;
	sf::Sprite mBackground;
	// nullptr if there is no pop-up.
	std::unique_ptr<GUI::PopUp> mPopUp;
};
