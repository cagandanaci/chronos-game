#pragma once

#include "BaseState.h"

class TitleState : public State
{
public:
	TitleState(StateStack& stack, Context context);

	virtual bool processEvents(const std::optional<sf::Event> event) override;
	virtual bool update(sf::Time dt) override;
	virtual void draw() override;

private:
	sf::Sprite mBackground;
	GUI::Container mGUIContainer;
	GUI::Label::Ptr mPromptLabel;
};
