#pragma once

#include "BaseState.h"

#include <SFML/Graphics.hpp>

class TitleState : public State
{
public:
	TitleState(StateStack& stack, Context context);
	virtual ~TitleState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	sf::Sprite mBackground;
	GUI::Container mGUIContainer;
};
