#include "PauseState.h"

#include <memory>

PauseState::PauseState(StateStack& stack, Context context)
	: State(stack, context)
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue ");
	continueButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 2.f));
	continueButton->move({ 0, -64.f });
	continueButton->setCallback([this]() {
		requestStackPop();
	});

	auto mainMenuButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Main Menu");
	mainMenuButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 2.f));
	mainMenuButton->setCallback([this]() {
		requestStackClear();
		requestStackPush(StateID::MainMenu);
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 2.f, getContext().window->getDefaultView().getSize().y / 2.f));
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

	mBackground.setFillColor(sf::Color(0, 0, 0, 150));
	mBackground.setSize(sf::Vector2f(getContext().window->getDefaultView().getSize()));
}

bool PauseState::processEvents(const sf::Event& event)
{
	if (const auto keyPressed = event.getIf<sf::Event::KeyPressed>())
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
	return false;
}

void PauseState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
