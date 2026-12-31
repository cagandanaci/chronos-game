#include "MenuState.h"
#include "GUI_Button.h"
#include "GUI_Label.h"
#include "MusicPlayer.h"

#include <memory>

MenuState::MenuState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground))
{
	auto startButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Start Game", GUI::ButtonPreset::TextOnly);
	startButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	startButton->move({ 0, -32.f });
	startButton->setCallback([this]() {
		requestStackPop();
		requestStackPush(StateID::Game);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game", GUI::ButtonPreset::TextOnly);
	exitButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	exitButton->move({ 0, 32.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	mGUIContainer.addToChildren(startButton);
	mGUIContainer.addToChildren(exitButton);

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "CHRONOS", GUI::LabelPreset::Title);
	titleLabel->setCharacterSize(64);
	titleLabel->setFillColor(sf::Color::Cyan);
	titleLabel->centerOrigin();
	titleLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 6.f));
	mGUIContainer.addToChildren(titleLabel);

	MusicPlayer::play(MusicID::Menu, MUSIC_VOLUME);
}

bool MenuState::processEvents(const sf::Event& event)
{
	mGUIContainer.processEvents(event);
	return false;
}

bool MenuState::update(sf::Time dt)
{
	mGUIContainer.update(dt);
	return false;
}

void MenuState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
