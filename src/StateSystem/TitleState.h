#pragma once

#include "MenuBackgroundState.h"

class TitleState : public MenuBackgroundState
{
public:
	TitleState(StateStack& stack, Context context);
	virtual ~TitleState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
};
