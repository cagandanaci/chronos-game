#include "Room.h"

Room::Room(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mTextureManager(textureManager)
{
	buildScene();
}

sf::Vector2f Room::getPlayerCenter()
{
	// Replace this with player's center.
	return mTestEntity->getPosition();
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

	if (mTestEntity->getCollisionBounds().findIntersection(mTestWall1->getCollisionBounds()))
		mTestEntity->onCollision(*mTestWall1, CollisionSide::Left);

	if (mTestEntity->getCollisionBounds().findIntersection(mTestWall2->getCollisionBounds()))
		mTestEntity->onCollision(*mTestWall2, CollisionSide::Right);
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

	// Filler
	auto filler = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::BackgroundFiller));
	filler->setPosition({ -400, -400 });
	filler->setScale({ 2.f, 2.f });
	filler->setTextureRect({ { 0, 0 },{ 1600, 1600 } });
	filler->setColor(sf::Color(40, 40, 40));
	mSceneLayers[Background]->attachChild(std::move(filler));

	// Background
	auto background = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Background));
	background->setScale({2.f, 2.f});
	sf::Vector2f backgroundSize = background->getCollisionBounds().size;
	mSceneLayers[Background]->attachChild(std::move(background));

	// Floor (Transparent)
	auto floor = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Empty), true);
	floor->setPosition({ -200, 1192 });
	floor->setScale({ 200.f, 1.f });
	mTestFloor = floor.get();
	mSceneLayers[Background]->attachChild(std::move(floor));

	// Left Wall (Transparent)
	auto leftWall = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Empty), true);
	leftWall->setScale({ 2.f, 300.f });
	mTestWall1 = leftWall.get();
	mSceneLayers[Background]->attachChild(std::move(leftWall));

	// Right Wall (Transparent)
	auto rightWall = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Empty), true);
	rightWall->setPosition({ backgroundSize.x - 24, 0 });
	rightWall->setScale({ 2.f, 300.f });
	mTestWall2 = rightWall.get();
	mSceneLayers[Background]->attachChild(std::move(rightWall));

	// Test entity
	auto testEntity = std::make_unique<TestEntity>(mTextureManager.get(TextureID::Player), PLAYER_FRAME_SIZE, PLAYER_HITBOX);
	testEntity->properties.gravityEnabled = true;
	testEntity->setPosition({ 100.f, 300.f });
	testEntity->setScale({ 3.f, 3.f });

	mTestEntity = testEntity.get();
	mSceneLayers[Objects]->attachChild(std::move(testEntity));
}
