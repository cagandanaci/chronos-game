#include "GameState.h"

#include <memory>
#include <string>

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *getContext().textureManager)
{
	/* Disabled until player is implemented.
	auto healthBar = std::make_shared<GUI::Bar>(
		*getContext().textureManager,
		Implement a way for the GameState to access player health and max health.
	);
	healthBar->setPosition({ 30.f, 30.f });
	healthBar->setScale({ 3.f, 3.f });

	mGUI_Container.addToChildren(healthBar);
	*/

	std::string text = "Press A-D to move left or right\nPress Space for jump.\nPress LMB for attack.";
	auto debugText = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), text);
	debugText->setCharacterSize(16);
	mGUI_Container.addToChildren(debugText);
}

bool GameState::processEvents(const sf::Event& event)
{
	if (event.is<sf::Event::FocusLost>() && mWorld.isPlayerAlive())
		requestStackPush(StateID::Pause);

	else if (const auto keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape && mWorld.isPlayerAlive())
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

	if (mWorld.isPlayerDeathFinished() && !mYouDiedPushed)
	{
		mDeathTimer += dt;
		if (mDeathTimer >= YOU_DIED_SCREEN_DELAY)
		{
			requestStackPush(StateID::YouDied);
			mYouDiedPushed = true;
		}
	}

	return false;
}

void GameState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	mWorld.render();
	window.setView(window.getDefaultView());
	window.draw(mGUI_Container);
}
