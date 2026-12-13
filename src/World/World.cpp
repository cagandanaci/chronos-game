#include "World.h"

World::World(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mWorldView(window.getDefaultView()),
	mTextureManager(textureManager),
	mRoom(window, textureManager)
{
}

void World::processEvents(const std::optional<sf::Event> event)
{
	mRoom.processEvents(event);
}

void World::update(sf::Time dt)
{
	mRoom.update(dt);
}

void World::render()
{
	sf::Vector2f viewCenter = mRoom.getPlayerCenter() + sf::Vector2f(0.f, -50.f);
	mWorldView.setCenter(viewCenter);

	mWindow.setView(mWorldView);
	mRoom.draw();
}