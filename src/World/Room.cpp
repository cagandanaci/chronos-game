#include "Room.h"

#include <algorithm>

namespace
{
	// The room bounds are checked as four walls placed right outside of the room,
	// so they can be handled the same way as the platforms.
	constexpr float WALL_THICKNESS = 200.f;

	// An invisible collidable node with fixed bounds, used for the room bounds.
	class BoundaryWall : public SceneNode
	{
	public:
		explicit BoundaryWall(const sf::FloatRect& bounds)
			: mBounds(bounds)
		{
			// Entities only get pushed out of the nodes that are blocks.
			collisionGroup = CollisionGroup::WorldStatic;
		}

		virtual sf::FloatRect getCollisionBounds() const override
		{
			return mBounds;
		}

	private:
		sf::FloatRect mBounds;
	};

	// Returns the side of the node that hit the other node, or std::nullopt if they don't overlap.
	// e.g: If A hits B with its left side, findHitSide(A, B) returns Left.
	std::optional<CollisionSide> findHitSide(const SceneNode& node, const SceneNode& other)
	{
		const sf::FloatRect bounds = node.getCollisionBounds();
		const sf::FloatRect otherBounds = other.getCollisionBounds();

		const std::optional<sf::FloatRect> overlap = bounds.findIntersection(otherBounds);

		if (!overlap)
			return std::nullopt;

		const sf::Vector2f center = bounds.position + bounds.size / 2.f;
		const sf::Vector2f otherCenter = otherBounds.position + otherBounds.size / 2.f;

		// The overlap is thinner on the axis that the collision happened on.
		if (overlap->size.x < overlap->size.y)
			return (center.x < otherCenter.x) ? CollisionSide::Right : CollisionSide::Left;

		return (center.y < otherCenter.y) ? CollisionSide::Bottom : CollisionSide::Top;
	}

	bool damageboxHits(const Pawn& attacker, const sf::FloatRect& target)
	{
		if (attacker.actionState != Pawn::ActionState::Attacking || attacker.isAnimationFinished())
			return false;

		const auto& frames = attacker.getDamageFrames();
		return std::find(frames.begin(), frames.end(), attacker.getCurrentFrameIndex()) != frames.end()
			&& attacker.getDamagebox().findIntersection(target).has_value();
	}

	void checkPawnHits(Entity& a, Entity& b)
	{
		auto* first = dynamic_cast<Pawn*>(&a);
		auto* second = dynamic_cast<Pawn*>(&b);
		if (!first || !second || first->getType() == second->getType()
			|| !first->isAlive() || !second->isAlive())
			return;

		Pawn& player = first->getType() == Pawn::Type::Player ? *first : *second;
		Pawn& enemy = first->getType() == Pawn::Type::Enemy ? *first : *second;
		const auto playerBounds = player.getCollisionBounds();
		const auto enemyBounds = enemy.getCollisionBounds();

		// Both attacks can land on the same frame. onHit changes the target's state.
		const bool playerHits = damageboxHits(player, enemyBounds);
		const bool enemyHits = enemyBounds.findIntersection(playerBounds).has_value()
			|| damageboxHits(enemy, playerBounds);

		if (playerHits)
			player.onHit(enemy);
		if (enemyHits)
			enemy.onHit(player);
	}

	// Calls onCollision for both of the colliding nodes, with the side of each node that was hit.
	//
	// Resolving a collision in Entity::onCollision moves the node, and it expects the two nodes to still overlap when it is called.
	// So the node that won't be pushed is notified first, and the second call is only made if the nodes still overlap.
	// If both nodes will be pushed, "a" is notified first, so pass the static node (platform, wall) as "a".
	void notifyCollision(SceneNode& a, SceneNode& b)
	{
		if (a.getCollisionTypeWith(b) == SceneNode::CollisionType::NoCollision)
			return;

		std::optional sideA = findHitSide(a, b);
		if (!sideA)
			return;

		CollisionSide sideB;

		if (*sideA == CollisionSide::Left || *sideA == CollisionSide::Right)
			sideB = (*sideA == CollisionSide::Left) ? CollisionSide::Right : CollisionSide::Left;
		else
			sideB = (*sideA == CollisionSide::Top) ? CollisionSide::Bottom : CollisionSide::Top;

		a.onCollision(b, *sideA);
		b.onCollision(a, sideB);
	}
}

Room::Room(sf::RenderWindow& window, const TextureManager& textureManager, RoomData data)
	: mWindow(window),
	mTextureManager(textureManager)
{
	buildScene(data);
}

sf::Vector2f Room::getPlayerCenter() const
{
	// Replace this with player's center.
	return mTestEntity->getPosition();
}

const sf::FloatRect& Room::getBounds() const
{
	return mRoomBounds;
}

sf::Vector2f Room::getPlayerSpawn() const
{
	return mPlayerSpawn;
}

void Room::processEvents(const sf::Event& event)
{
}

void Room::beginPlay()
{
	mSceneGraph.beginPlay();
}

void Room::update(sf::Time dt)
{
	mSceneGraph.update(dt);

	checkCollisions();
}

void Room::draw()
{
	mWindow.draw(mSceneGraph);
}

void Room::buildScene(RoomData& data)
{
	// Room bounds and spawn point
	mRoomBounds = data.bounds;
	mPlayerSpawn = data.playerSpawn;

	const sf::Vector2f position = mRoomBounds.position;
	const sf::Vector2f size = mRoomBounds.size;

	// Left, right, top and bottom walls.
	mBoundaryWalls.push_back(std::make_unique<BoundaryWall>(
		sf::FloatRect({ position.x - WALL_THICKNESS, position.y - WALL_THICKNESS }, { WALL_THICKNESS, size.y + 2.f * WALL_THICKNESS })));
	mBoundaryWalls.push_back(std::make_unique<BoundaryWall>(
		sf::FloatRect({ position.x + size.x, position.y - WALL_THICKNESS }, { WALL_THICKNESS, size.y + 2.f * WALL_THICKNESS })));
	mBoundaryWalls.push_back(std::make_unique<BoundaryWall>(
		sf::FloatRect({ position.x, position.y - WALL_THICKNESS }, { size.x, WALL_THICKNESS })));
	mBoundaryWalls.push_back(std::make_unique<BoundaryWall>(
		sf::FloatRect({ position.x, position.y + size.y }, { size.x, WALL_THICKNESS })));

	// Creating the layers.
	for (std::size_t i = 0; i < LayerCount; ++i)
	{
		SceneNode::Ptr layer = std::make_unique<SceneNode>();
		mSceneLayers[i] = layer.get();
		mSceneGraph.attachChild(std::move(layer));
	}

	// Filler
	auto filler = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::BackgroundFiller));
	filler->setPosition({ -600, -600 });
	filler->setScale({ 2.5f, 2.5f });
	filler->setTextureRect({ { 0, 0 },{ 1600, 1600 } });
	filler->setColor(sf::Color(40, 40, 40));
	mSceneLayers[Background]->attachChild(std::move(filler));

	// Background, stretched to fit the room bounds.
	const sf::Texture& backgroundTexture = mTextureManager.get(TextureID::Background);

	auto background = std::make_unique<SpriteNode>(backgroundTexture);
	background->setPosition(mRoomBounds.position);
	background->setScale({ mRoomBounds.size.x / backgroundTexture.getSize().x, mRoomBounds.size.y / backgroundTexture.getSize().y });
	mSceneLayers[Background]->attachChild(std::move(background));

	// Platforms
	for (auto& platform : data.platforms)
	{
		mPlatforms.push_back(platform.get());
		mSceneLayers[Platforms]->attachChild(std::move(platform));
	}

	// Test entity
	auto testEntity = std::make_unique<TestEntity>(mTextureManager.get(TextureID::Player), PLAYER_FRAME_SIZE, PLAYER_HITBOX);
	testEntity->setPosition(mPlayerSpawn);
	testEntity->setScale({ 4.f, 4.f });
	mTestEntity = testEntity.get();
	mEntities.push_back(testEntity.get());
	mSceneLayers[Player]->attachChild(std::move(testEntity));

	// Test enemy
<<<<<<< HEAD
	auto testEnemy = std::make_unique<Knight>(mTextureManager.get(TextureID::Knight), mTestEntity);
	testEnemy->setPosition({1400.f, 1000.f});
	testEnemy->setScale({ 3.f, 3.f });
=======
	auto testEnemy = std::make_unique<TestEnemy>(mTextureManager.get(TextureID::Knight), mTestEntity);
	testEnemy->setPosition({ 1400.f, 200.f });
	testEnemy->setScale({ 2.5f, 2.5f });
>>>>>>> a71488284b9a41def421777989223b1d324335f8
	mEntities.push_back(testEnemy.get());
	mSceneLayers[Objects]->attachChild(std::move(testEnemy));

	// Begin Play
	beginPlay();
}

void Room::checkCollisions()
{
	// Every pair is checked with fresh bounds (inside notifyCollision), because onCollision can move the nodes.
	for (std::size_t i = 0; i < mEntities.size(); ++i)
	{
		Entity& entity = *mEntities[i];

		// Room bounds
		for (const SceneNode::Ptr& wall : mBoundaryWalls)
			notifyCollision(*wall, entity);

		// Platforms
		for (SpriteNode* platform : mPlatforms)
			notifyCollision(*platform, entity);

		// Other entities
		for (std::size_t j = i + 1; j < mEntities.size(); ++j)
		{
			Entity& other = *mEntities[j];
			checkPawnHits(entity, other);
			notifyCollision(entity, other);
		}
	}
}