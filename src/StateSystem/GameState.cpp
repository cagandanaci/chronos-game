#include "GameState.h"

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *getContext().textureManager)
{
	auto healthBar = std::make_shared<GUI::Bar>(
		*getContext().textureManager,
		mWorld.getTempSpriteHealth(),
		mWorld.getTempSpriteMaxHealth()
	);
	healthBar->setPosition({ 30.f, 30.f });
	healthBar->setScale({ 3.f, 3.f });

	mGUI_Container.addToChildren(healthBar);
}

bool GameState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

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
	sf::RenderWindow& world = *getContext().window;

	mWorld.render();
	world.setView(world.getDefaultView());
	world.draw(mGUI_Container);

	sf::Text debugText(getContext().fontManager->get(FontID::PixelOp));
	debugText.setString("DEBUG: Press NumpadPlus and NumpadMinus to move the health bar.");
	debugText.setCharacterSize(24);
	world.draw(debugText);
}
