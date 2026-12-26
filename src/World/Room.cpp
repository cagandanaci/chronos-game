#include "Room.h"
#include "Knight.h"
#include "Wizard.h"
#include "Robot.h"
#include "BossRobot.h"
#include "Minotaur.h"
#include "Constants.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>

// TODO(Bedirhan): Use the notes to create the rooms. Before doing so:
//
// 1. Add a list of EnemyData as a member of RoomData. Check Enemy.h to see the EnemyData struct.
//
// 2. Rename platforms to sprite nodes in RoomData and the mPlatforms member in Room.h. You 
// can use Right Click -> Rename in Visual Studio for that.
//
// 3. Add an assertion to Room that checks that each room has at most one boss. mBoss should point 
// to the enemy that has isBoss = true. Rooms 1 and 2 are not 
// planned to have a boss, only Room 4 in Level 2.
//
// 4. You can find the information on the implementation of the teleporter from line 347 onwards. The
// projectile data that will be used by the wizard and the robot is on lines 308 and 325 respectively.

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
		if (attacker.getActionState() != Pawn::ActionState::Attacking)
			return false;

		const std::vector<int>& frames = attacker.getDamageFrames();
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

		Pawn& player = first->getType() == Entity::PawnType::Player ? *first : *second;
		Pawn& enemy = first->getType() == Entity::PawnType::Enemy ? *first : *second;
		const auto playerBounds = player.getCollisionBounds();
		const auto enemyBounds = enemy.getCollisionBounds();

		// Both attacks can land on the same frame. onHit changes the target's state.
		const bool playerDamageboxHits = damageboxHits(player, enemyBounds);
		const bool enemyDamageboxHits = damageboxHits(enemy, playerBounds);
		const bool enemyHits = enemyBounds.findIntersection(playerBounds).has_value();

		if (playerDamageboxHits)
			player.onHit(enemy);
		// Contact damage only counts if no damagebox hit this frame, so the player isn't hit twice in a frame.
		// This includes the player's damagebox hitting a hurting shield, which already hurts the player in takeDamage.
		if (enemy.isAlive() && enemyDamageboxHits)
			enemy.onHit(player);
		else if (enemy.isAlive() && enemyHits && !playerDamageboxHits)
			enemy.onHit(player, false);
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

float Room::getPlayerHealth() const
{
	if (!mPlayer)
		return PLAYER_MAX_HEALTH;

	return mPlayer->getHealth();
}

float Room::getPlayerMaxHealth() const
{
	if (!mPlayer)
		return PLAYER_MAX_HEALTH;

	return mPlayer->maxHealth;
}

int Room::getPlayerHealCount() const
{
	return mPlayer->healCount;
}

bool Room::isPlayerAlive() const
{
	return !mPlayer || mPlayer->isAlive();
}

bool Room::isPlayerDeathFinished() const
{
	return mPlayer && mPlayer->getActionState() == Pawn::ActionState::Dead && mPlayer->isAnimationFinished();
}

bool Room::hasBoss() const
{
	return mBoss != nullptr;
}

float Room::getBossHealth() const
{
	if (!mBoss)
		return -1;

	return mBoss->isAlive() ? mBoss->getHealth() : -1;
}

float Room::getBossMaxHealth() const
{
	if (!mBoss)
		return -1;

	return mBoss->maxHealth;
}

sf::Vector2f Room::getPlayerCenter() const
{
	return mPlayer->getCollisionBounds().getCenter();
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

void Room::update(sf::Time dt)
{
	// Begin Play for the nodes that haven't begun play before.
	mSceneGraph.beginPlay();

	mSceneGraph.update(dt);

	collectProjectiles();
	checkCollisions();
	checkProjectiles();
	removeDeadEnemies();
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
	auto filler = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::BackgroundFiller1));
	filler->setPosition(mRoomBounds.position + sf::Vector2f{ -3000.f, -3000.f });
	filler->setScale({ 4.f, 4.f });
	filler->setTextureRect({ { 0, 0 },{ 5000, 5000 } });
	filler->setColor(sf::Color(40, 40, 40));
	mSceneLayers[Background]->attachChild(std::move(filler));

	// Background, stretched to fit the room bounds.
	const sf::Texture& backgroundTexture = mTextureManager.get(TextureID::Room1Background);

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

	// Player
	auto player = std::make_unique<::Player>(mTextureManager.get(TextureID::Player));
	player->setPosition(mPlayerSpawn);
	player->setScale(PLAYER_SCALE);
	mPlayer = player.get();
	mPlayer->invincible = false;
	mPlayer->drawHitbox = false;
	mPlayer->drawDamagebox = false;
	mEntities.push_back(player.get());
	mSceneLayers[Player]->attachChild(std::move(player));
	

	// Test enemies
	
	auto testEnemy = std::make_unique<Knight>(mTextureManager.get(TextureID::Knight), mPlayer);
	testEnemy->setPosition({ 700.f, 0.f });
	testEnemy->setScale(ROOM1_SCALE);
	mEntities.push_back(testEnemy.get());
	mSceneLayers[Objects]->attachChild(std::move(testEnemy));

	auto testMinotaur = std::make_unique<Minotaur>(mTextureManager.get(TextureID::Minotaur), mPlayer);
	testMinotaur->setPosition({ 700.f, -32.f });
	testMinotaur->setScale(ROOM1_SCALE);
	// mEntities.push_back(testMinotaur.get());
	// mSceneLayers[Objects]->attachChild(std::move(testMinotaur));
	
	ProjectileData fireball{
		&mTextureManager.get(TextureID::Fireball),
		WIZARD_FIREBALL_HITBOX,
		WIZARD_FIREBALL_FRAME_SIZE,
		WIZARD_FIREBALL_SCALE,
		WIZARD_FIREBALL_SPEED,
		WIZARD_FIREBALL_DAMAGE,
		AnimationClip(0, WIZARD_FIREBALL_FLY_FRAME_COUNT, WIZARD_FIREBALL_FLY_FRAME_DURATION),
		AnimationClip(0, WIZARD_FIREBALL_COLLIDE_FRAME_COUNT, WIZARD_FIREBALL_COLLIDE_FRAME_DURATION, false)
	};

	auto testWizard = std::make_unique<Wizard>(mTextureManager.get(TextureID::Wizard), mPlayer, fireball);
	testWizard->setPosition({ 450.f, 0.f });
	testWizard->setScale(ROOM1_SCALE);
	mEntities.push_back(testWizard.get());
	mSceneLayers[Objects]->attachChild(std::move(testWizard));

	ProjectileData robotBullet{
		&mTextureManager.get(TextureID::RobotBullet),
		ROBOT_BULLET_HITBOX,
		ROBOT_BULLET_FRAME_SIZE,
		ROBOT_BULLET_SCALE,
	};

	auto testRobot = std::make_unique<Robot>(mTextureManager.get(TextureID::Robot), mPlayer, robotBullet);
	testRobot->setPosition({ 1220.f, -32.f });
	testRobot->setScale(ROBOT_SCALE);
	// mEntities.push_back(testRobot.get());
	// mSceneLayers[Objects]->attachChild(std::move(testRobot));

	// The boss's jump points are BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE inside the left and right room walls.
	auto testBossRobot = std::make_unique<BossRobot>(mTextureManager.get(TextureID::BossRobot), mTextureManager.get(TextureID::DeathRayStart), mTextureManager.get(TextureID::DeathRay), mPlayer,
		std::make_pair(mRoomBounds.position.x + BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE, mRoomBounds.position.x + mRoomBounds.size.x - BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE), robotBullet);
	testBossRobot->setPosition({ 1220.f, -32.f });
	testBossRobot->setScale(BOSS_ROBOT_SCALE);
	mBoss = testBossRobot.get();
	// mEntities.push_back(testBossRobot.get());
	// mSceneLayers[Objects]->attachChild(std::move(testBossRobot));

	// INFO FOR TELEPORTER, THIS ONE IS A TEST VERSION, THIS IS NOT HOW IT SHOULD BE IMPLEMENTED.

	// For the actual rooms, teleporters should be created when all enemies are dead 
	// (and if there is a boss, the check should skip it, because its body isn't removed, 
	// and ask mBoss if it's alive instead).
	auto teleporter = std::make_unique<AnimatedSpriteNode>(mTextureManager.get(TextureID::Teleporter),
		sf::Vector2i{ 64, 64 }, 
		SceneNode::CollisionGroup::DetectionZone);
	// The bottom left corner is the most intuitive origin for the teleporter.
	teleporter->setOrigin({ 0, teleporter->getCollisionBounds().size.y });
	teleporter->setPosition({ 800.f, 32.f });
	teleporter->setScale({ 4.f, 4.f });
	enum class TeleporterAnim { Idle, Teleportation };
	teleporter->animationComp.addClip(TeleporterAnim::Idle, AnimationClip(0, 4, sf::seconds(0.1f)), true);
	teleporter->animationComp.addClip(TeleporterAnim::Teleportation, AnimationClip(1, 18, sf::seconds(0.1f), false));
	// There will only be one teleporter. Add a fitting line to detect it. DetectionZone ignores collision with everything but the player.
	// When it detects the player, the room should call the Entity::disappear function. It will ask for a duration, which should be the Teleportation 
	// animation clip's duration. Use animationComp.getCurrentClipDuration to get it. This function will set the player invisible after playing an
	// animation through code. After it's invisible, it should be detached from the scene graph, moved to the World, attached 
	// to the scene graph in the next room before it's built, and set visible (invisible = false) again.
	mSceneLayers[Teleportation]->attachChild(std::move(teleporter));

	auto platform = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::BlackTexture), SceneNode::CollisionGroup::Platform);
	platform->setPosition({ 400.f, -250.f });
	platform->setScale({ 30.f, 1.f });
	mPlatforms.push_back(platform.get());
	mSceneLayers[Platforms]->attachChild(std::move(platform));

	auto spikes = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Spikes), SceneNode::CollisionGroup::KillZone);
	spikes->setPosition({ 700.f, -48.f });
	spikes->setScale({ 3.f, 3.f });
	// mPlatforms.push_back(spikes.get());
	// mSceneLayers[Platforms]->attachChild(std::move(spikes));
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

	// TODO(Bedirhan): Because floors don't change after buildScene, it is worth considering
	// moving this floors vector to a member variable.

	// Grounded states are updated once every collision is resolved.
	std::vector<SceneNode*> floors;
	floors.reserve(mBoundaryWalls.size() + mPlatforms.size());

	for (const SceneNode::Ptr& wall : mBoundaryWalls)
		floors.push_back(wall.get());

	for (SpriteNode* platform : mPlatforms)
		floors.push_back(platform);

	for (Entity* entity : mEntities)
	{
		entity->updateGrounded(floors);

		if (auto* enemy = dynamic_cast<Enemy*>(entity))
			enemy->updateLedgeAhead(floors);
	}
}

void Room::collectProjectiles()
{
	// Attach new shots after the scene graph has finished updating its children.
	for (Entity* entity : mEntities)
	{
		auto* pawn = dynamic_cast<Pawn*>(entity);
		if (!pawn)
			continue;

		auto shot = pawn->projectileComp.takeCurrentProjectile();
		if (!shot)
			continue;

		Projectile* projectile = shot.get();
		mSceneLayers[Projectiles]->attachChild(std::move(shot));
		mProjectiles.push_back(projectile);
	}
}

void Room::checkProjectiles()
{
	for (Projectile* projectile : mProjectiles)
	{
		// Stop at the first valid impact. Friendly pawns do not mark the shot.
		for (const auto& wall : mBoundaryWalls)
		{
			if (projectile->isMarkedForRemoval())
				break;
			notifyCollision(*wall, *projectile);
		}

		for (SpriteNode* platform : mPlatforms)
		{
			if (projectile->isMarkedForRemoval())
				break;
			notifyCollision(*platform, *projectile);
		}

		for (Entity* entity : mEntities)
		{
			if (projectile->isMarkedForRemoval())
				break;
			notifyCollision(*entity, *projectile);
		}
	}

	// The layer owns each projectile. Detach only after all collision checks.
	auto removed = std::remove_if(mProjectiles.begin(), mProjectiles.end(),
		[this](Projectile* projectile)
		{
			if (!projectile->isMarkedForRemoval())
				return false;

			mSceneLayers[Projectiles]->detachChild(*projectile);
			return true;
		});
	mProjectiles.erase(removed, mProjectiles.end());
}

void Room::removeDeadEnemies()
{
	auto removed = std::remove_if(mEntities.begin(), mEntities.end(),
		[this](Entity* entity)
		{
			auto* enemy = dynamic_cast<Enemy*>(entity);
			if (!enemy || !enemy->isMarkedForRemoval())
				return false;

			mSceneLayers[Objects]->detachChild(*enemy);
			return true;
		});
	mEntities.erase(removed, mEntities.end());
}
