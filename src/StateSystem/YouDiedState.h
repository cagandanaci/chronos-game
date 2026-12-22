#pragma once

#include "BaseState.h"

class YouDiedState : public State
{
public:
	YouDiedState(StateStack& stack, Context context);
	virtual ~YouDiedState() = default;

	virtual bool processEvents(const sf::Event& event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	sf::RectangleShape mBackground;
	GUI::Container mGUI_Container;

	std::shared_ptr<GUI::Label> mTitle;
	std::shared_ptr<GUI::Label> mPrompt;
};
