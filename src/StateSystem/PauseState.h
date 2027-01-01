#pragma once

#include "OverlayState.h"

class PauseState : public OverlayState
{
public:
	PauseState(StateStack& stack, Context context);
	virtual ~PauseState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
};
