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
	mSceneGraph.update(dt);

	// Temporary collision checking.
	if (mTestEntity->getCollisionBounds().findIntersection(mTestFloor->getCollisionBounds()))
		mTestEntity->onCollision(*mTestFloor, CollisionSide::Bottom);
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

	// Test floor
	auto testFloor = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::TestFloor), true);
	testFloor->setPosition({ 0, 600 - 64 });
	testFloor->setScale({ 5.f, 1.f });
	mTestFloor = testFloor.get();
	mSceneLayers[Background]->attachChild(std::move(testFloor));

	// Test entity
	auto testEntity = std::make_unique<TestEntity>(mTextureManager.get(TextureID::Player), PLAYER_FRAME_SIZE);
	testEntity->properties.gravityEnabled = true;
	testEntity->setPosition({ 100.f, 300.f });
	testEntity->setScale({ 3.f, 3.f });

	mTestEntity = testEntity.get();
	mSceneLayers[Objects]->attachChild(std::move(testEntity));
}
