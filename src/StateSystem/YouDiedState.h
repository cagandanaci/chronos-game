#pragma once

#include "OverlayState.h"

class YouDiedState : public OverlayState
{
public:
	YouDiedState(StateStack& stack, Context context);
	virtual ~YouDiedState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;

private:
	std::shared_ptr<GUI::Label> mTitle;
	std::shared_ptr<GUI::Label> mPrompt;
};
