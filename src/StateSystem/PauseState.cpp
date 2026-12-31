#include "PauseState.h"
#include "Input.h"
#include "SoundPlayer.h"

#include <memory>

PauseState::PauseState(StateStack& stack, Context context)
	: State(stack, context)
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue ");
	continueButton->setPosition(getContext().window->getDefaultView().getCenter());
	continueButton->move({ 0, -64.f });
	continueButton->setCallback([this]() {
		requestStackPop();
	});

	auto mainMenuButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Main Menu");
	mainMenuButton->setPosition(getContext().window->getDefaultView().getCenter());
	mainMenuButton->setCallback([this]() {
		requestStackClear();
		requestStackPush(StateID::MainMenu);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setPosition(getContext().window->getDefaultView().getCenter());
	exitButton->move({ 0, 64.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	auto pauseLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "PAUSE", GUI::LabelPreset::Title);
	pauseLabel->centerOrigin();
	pauseLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 5.f));

	mGUIContainer.addToChildren(continueButton);
	mGUIContainer.addToChildren(mainMenuButton);
	mGUIContainer.addToChildren(exitButton);
	mGUIContainer.addToChildren(pauseLabel);

	mBackground.setFillColor(sf::Color(0, 0, 0, 180));
	mBackground.setSize(sf::Vector2f(getContext().window->getDefaultView().getSize()));
}

bool PauseState::processEvents(const sf::Event& event)
{
	mGUIContainer.processEvents(event);
	return false;
}

bool PauseState::update(sf::Time dt)
{
	if (Input::isJustPressed(Input::ID::Cancel) || Input::isJustPressed(Input::ID::Pause))
	{
		SoundPlayer::play(SoundID::Cancel, 10.f);
		requestStackPop();
		return false;
	}

	mGUIContainer.update(dt);
	return false;
}

void PauseState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
