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
	mRoom.draw();
}