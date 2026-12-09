#include "World.h"

World::World(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mWorldView(window.getDefaultView()),
	mTextureManager(textureManager),
	mBackground(mTextureManager.get(TextureID::Background)),
	mTestEntity(mTextureManager.get(TextureID::Player), PLAYER_FRAME_SIZE)
{
	mTestEntity.properties.gravityEnabled = false;
	mTestEntity.properties.dragEnabled = false;
	mTestEntity.setPosition({ 100.f, 300.f });
	mTestEntity.setScale({ 3.f, 3.f });
}

void World::processEvents(const std::optional<sf::Event> event)
{
}

void World::update(sf::Time dt)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
	{
		mTestEntity.acceleration.x = 4000.f;
		std::cout << "Input D" << std::endl;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
	{
		mTestEntity.acceleration.x = -4000.f;
		std::cout << "Input A" << std::endl;
	}
	if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
		mTestEntity.acceleration.x = 0.f;

	mTestEntity.update(dt);
}

void World::render()
{
	mWindow.draw(mBackground);
	mWindow.draw(mTestEntity);
}