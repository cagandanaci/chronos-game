#include "YouDiedState.h"
#include "Input.h"
#include "SoundPlayer.h"

YouDiedState::YouDiedState(StateStack& stack, Context context)
	: State(stack, context)
{
	auto youDiedLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "you died label", GUI::LabelPreset::Title);
	youDiedLabel->setText("YOU DIED");
	youDiedLabel->setCharacterSize(128.f);
	youDiedLabel->setFillColor(sf::Color(190, 0, 0));
	youDiedLabel->centerOrigin();
	youDiedLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 3.f));
	youDiedLabel->setFadePeriod(3.f);
	youDiedLabel->blinkToOpaque(true);
	mTitle = youDiedLabel;

	auto promptLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "you died prompt");
	promptLabel->setText("Press any button to continue.");
	promptLabel->centerOrigin();
	promptLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x /2.f, getContext().window->getDefaultView().getSize().y * 0.75f));
	promptLabel->setFadePeriod(3.f);
	promptLabel->setTransparent();
	mPrompt = promptLabel;

	mGUI_Container.addToChildren(youDiedLabel);
	mGUI_Container.addToChildren(promptLabel);

	mBackground.setFillColor(sf::Color(0, 0, 0, 185));
	mBackground.setSize(sf::Vector2f(getContext().window->getDefaultView().getSize()));

	SoundPlayer::play(SoundID::Death, 90.f, 0.5f);
}

bool YouDiedState::processEvents(const sf::Event& event)
{
	if (Input::isAnyInputPressed(event) && mPrompt->getFillColor().a >= 255.f)
	{
		requestStackClear();
		requestStackPush(StateID::Game);
	}

	return false;
}

bool YouDiedState::update(sf::Time dt)
{
	mGUI_Container.update(dt);
	
	if (mTitle->getFillColor().a < 255.f)
		mPrompt->blinkToOpaque(true);

	return false;
}

void YouDiedState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUI_Container);
}
