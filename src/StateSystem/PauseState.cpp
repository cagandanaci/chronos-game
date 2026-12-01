#include "PauseState.h"

PauseState::PauseState(StateStack& stack, Context context)
	: State(stack, context)
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue ");
	continueButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	continueButton->move({ 0, -64.f });
	continueButton->setCallback([this]() {
		requestStackPop();
	});

	auto mainMenuButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Main Menu");
	mainMenuButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	mainMenuButton->setCallback([this]() {
		requestStackClear();
		requestStackPush(StateID::MainMenu);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	exitButton->move({ 0, 64.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	auto pauseLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "PAUSE");
	pauseLabel->setCharacterSize(80);
	pauseLabel->setFillColor(sf::Color(190, 0, 0));
	pauseLabel->setOutlineColor(sf::Color::Black);
	pauseLabel->setOutlineThickness(2.f);
	pauseLabel->centerOrigin();
	pauseLabel->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 4.f));

	mGUIContainer.addToChildren(continueButton);
	mGUIContainer.addToChildren(mainMenuButton);
	mGUIContainer.addToChildren(exitButton);
	mGUIContainer.addToChildren(pauseLabel);

	mBackground.setFillColor(sf::Color(0, 0, 0, 150));
	mBackground.setSize(BOUNDS_SIZE);
}

bool PauseState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();
	else if (const auto keyPressed = event->getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
		{
			requestStackPop();
			return false;
		}
	}

	mGUIContainer.processEvents(event);
	return false;
}

bool PauseState::update(sf::Time dt)
{
	mGUIContainer.update(dt);
	mGUIContainer.updateHover(sf::Mouse::getPosition(*getContext().window));
	return false;
}

void PauseState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
