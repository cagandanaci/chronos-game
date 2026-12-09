#include "GameState.h"

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *getContext().textureManager)
{
	/* Disabled until player is implemented.
	auto healthBar = std::make_shared<GUI::Bar>(
		*getContext().textureManager,
		mWorld.getPlayerHealth(),		// Implement these
		mWorld.getPlayerMaxHealth()		// Implement these
	);
	healthBar->setPosition({ 30.f, 30.f });
	healthBar->setScale({ 3.f, 3.f });

	mGUI_Container.addToChildren(healthBar);
	*/

	std::string text = "Press A-D to move left or right\nPress Space for attack.\nGravity is disabled";
	auto debugText = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), text);
	debugText->setCharacterSize(16);
	mGUI_Container.addToChildren(debugText);
}

bool GameState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

	if (const auto keyPressed = event->getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
		{
			requestStackPush(StateID::Pause);
		}
	}

	mWorld.processEvents(event);
	return false;
}

bool GameState::update(sf::Time dt)
{
	mWorld.update(dt);
	mGUI_Container.update(dt);
	return false;
}

void GameState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	mWorld.render();
	window.setView(window.getDefaultView());
	window.draw(mGUI_Container);
}
