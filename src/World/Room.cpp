#include "Room.h"

Room::Room(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mTextureManager(textureManager)
{
	buildScene();
}

void Room::processEvents(const std::optional<sf::Event> event)
{
}

void Room::update(sf::Time dt)
{
	// Temporary input for the test entity (moved from World), the player will handle its own input later.
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
	{
		mTestEntity->acceleration.x = 4000.f;
		std::cout << "Input D" << std::endl;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
	{
		mTestEntity->acceleration.x = -4000.f;
		std::cout << "Input A" << std::endl;
	}
	if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
		mTestEntity->acceleration.x = 0.f;

	mSceneGraph.update(dt);
}

void Room::draw()
{
	mWindow.draw(mSceneGraph);
}

void Room::buildScene()
{
	// Creating the layers.
	for (std::size_t i = 0; i < LayerCount; ++i)
	{
		SceneNode::Ptr layer = std::make_unique<SceneNode>();
		mSceneLayers[i] = layer.get();
		mSceneGraph.attachChild(std::move(layer));
	}

	// Background
	auto background = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Background));
	mSceneLayers[Background]->attachChild(std::move(background));

	// Test entity
	auto testEntity = std::make_unique<TestEntity>(mTextureManager.get(TextureID::Player), PLAYER_FRAME_SIZE);
	testEntity->properties.gravityEnabled = false;
	testEntity->properties.dragEnabled = false;
	testEntity->setPosition({ 100.f, 300.f });
	testEntity->setScale({ 3.f, 3.f });

	mTestEntity = testEntity.get();
	mSceneLayers[Objects]->attachChild(std::move(testEntity));
}
