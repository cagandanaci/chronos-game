#include "MenuState.h"
#include "GUI_Button.h"
#include "GUI_Label.h"

MenuState::MenuState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground))
{
	auto startButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Start Game");
	startButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	startButton->move({ 20, -32.f });
	startButton->setCallback([this]() {
		requestStackPop();
		requestStackPush(StateID::Game);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	exitButton->move({ 20, 32.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	auto testTextOnlyButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "test", GUI::ButtonPreset::TextOnly);
	testTextOnlyButton->setPosition({ 400.f, 400.f });
	testTextOnlyButton->setText("TEST BUTTON");
	
	mGUIContainer.addToChildren(startButton);
	mGUIContainer.addToChildren(exitButton);
	mGUIContainer.addToChildren(testTextOnlyButton);

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "CHRONOS", GUI::LabelPreset::Title);
	titleLabel->setCharacterSize(64);
	titleLabel->centerOrigin();
	titleLabel->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 6.f));
	mGUIContainer.addToChildren(titleLabel);
}

bool MenuState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

	mGUIContainer.processEvents(event);
	return false;
}

bool MenuState::update(sf::Time dt)
{
	mGUIContainer.update(dt);
	mGUIContainer.updateHover(sf::Mouse::getPosition(*getContext().window));
	return false;
}

void MenuState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
