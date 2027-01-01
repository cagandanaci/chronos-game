#include "PauseState.h"
#include "Input.h"
#include "SoundPlayer.h"

#include <memory>

PauseState::PauseState(StateStack& stack, Context context)
	: OverlayState(stack, context)
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue Button", GUI::ButtonPreset::TextOnly);
	continueButton->setText("Continue");
	continueButton->setTextOutlineThickness(2.f);
	continueButton->setPosition(getContext().window->getDefaultView().getCenter());
	continueButton->move({ 0, -32.f });
	continueButton->setCallback([this]() {
		requestStackPop();
	});

	auto mainMenuButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Main Menu Button", GUI::ButtonPreset::TextOnly);
	mainMenuButton->setText("Main Menu");
	mainMenuButton->setTextOutlineThickness(2.f);
	mainMenuButton->setPosition(getContext().window->getDefaultView().getCenter());
	mainMenuButton->move({ 0, 32.f });
	mainMenuButton->setCallback([this]() {
		requestStackClear();
		requestStackPush(StateID::MainMenu);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Button", GUI::ButtonPreset::TextOnly);
	exitButton->setText("Save & Exit");
	exitButton->setTextOutlineThickness(2.f);
	exitButton->setPosition(getContext().window->getDefaultView().getCenter());
	exitButton->move({ 0, 96.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	auto pauseLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "Pause Label", GUI::LabelPreset::Title);
	pauseLabel->setText("PAUSE");
	pauseLabel->setOutlineThickness(3.f);
	pauseLabel->centerOrigin();
	pauseLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 5.f));

	mGUIContainer.addToChildren(continueButton);
	mGUIContainer.addToChildren(mainMenuButton);
	mGUIContainer.addToChildren(exitButton);
	mGUIContainer.addToChildren(pauseLabel);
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
