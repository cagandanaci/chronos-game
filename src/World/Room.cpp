#include "Room.h"
#include "Knight.h"
#include "Wizard.h"
#include "Robot.h"
#include "BossRobot.h"
#include "Minotaur.h"
#include "Constants.h"

#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <cstddef>
#include <optional>
#include <utility>

// TODO(Bedirhan): Use the notes to create the rooms. Only Level 2, Room 4
// should have a boss. See the teleporter notes and the fireball and robotBullet
// examples in buildScene below.
//
// NEW: Implement the system for spawning permanent upgrades (see Upgrade.h) when
// all enemies die in the last room of the level. The upgrade always spawns 50px to
// the left of the teleporter. The teleporter in the last room now spawns when the
// permanent upgrade is collected by the player, (NEW) unless player's permenant upgrade
// slots are full, if so then both the teleporter and upgrade spawn together. Whenever 
// player passes a level that it hasn't passed yet this playthrough, the slot is incremented
// by one. See how temporary upgrades are spawned whenever an enemy dies in Room::spawnUpgrades.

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

	struct CollisionInfo
	{
		CollisionInfo(CollisionSide side, float push) : side(side), push(push) {}

		CollisionSide side;
		float push;
	};

	// Returns the side of the node that hit the other node, or std::nullopt if they don't overlap.
	// e.g: If A hits B with its left side, findCollisionInfo(A, B) returns Left.
	std::optional<CollisionInfo> findCollisionInfo(const SceneNode& node, const SceneNode& other)
	{
		const sf::FloatRect bounds = node.getCollisionBounds();
		const sf::FloatRect otherBounds = other.getCollisionBounds();

		const std::optional<sf::FloatRect> overlap = bounds.findIntersection(otherBounds);

		if (!overlap)
			return std::nullopt;

		const sf::FloatRect lastBounds = node.getLastCollisionBounds();
		const sf::FloatRect otherLastBounds = other.getLastCollisionBounds();

		// If the nodes were apart in the last tick, the side is known from where they were, no matter how fast they move.
		if (!lastBounds.findIntersection(otherLastBounds))
		{
			// Checked first, so a node that lands on a corner stands on it instead of being pushed off.
			if (lastBounds.position.y + lastBounds.size.y <= otherLastBounds.position.y)
				return CollisionInfo(CollisionSide::Bottom, overlap->size.y);
			if (lastBounds.position.x + lastBounds.size.x <= otherLastBounds.position.x)
				return CollisionInfo(CollisionSide::Right, overlap->size.x);
			if (lastBounds.position.x >= otherLastBounds.position.x + otherLastBounds.size.x)
				return CollisionInfo(CollisionSide::Left, overlap->size.x);
			if (lastBounds.position.y >= otherLastBounds.position.y + otherLastBounds.size.y)
				return CollisionInfo(CollisionSide::Top, overlap->size.y);
		}

		const sf::Vector2f center = bounds.getCenter();
		const sf::Vector2f otherCenter = otherBounds.getCenter();

		// The nodes already overlapped in the last tick.
		// The overlap is thinner on the axis that the collision happened on.
		if (overlap->size.x < overlap->size.y)
			return CollisionInfo((center.x < otherCenter.x) ? CollisionSide::Right : CollisionSide::Left, overlap->size.x);

		return CollisionInfo((center.y < otherCenter.y) ? CollisionSide::Bottom : CollisionSide::Top, overlap->size.y);
	}

	bool damageboxHits(const Pawn& attacker, const sf::FloatRect& target)
	{
		return attacker.getActionState() == Pawn::ActionState::Attacking
			&& attacker.getDamagebox().findIntersection(target).has_value();
	}

	void checkPawnHits(Pawn& a, Pawn& b)
	{
		using Group = SceneNode::CollisionGroup;
		if (a.getCollisionTypeWith(b) != SceneNode::CollisionType::Overlap
			|| !a.isAlive() || !b.isAlive())
			return;

		// Resolve player attacks first, independent of insertion order.
		Pawn* first = &a;
		Pawn* second = &b;
		if (b.collisionGroup == Group::Player)
			std::swap(first, second);

		// Capture both attack boxes before a hit can change either pawn's state.
		const auto firstBounds = first->getCollisionBounds();
		const auto secondBounds = second->getCollisionBounds();
		const bool firstAttack = damageboxHits(*first, secondBounds);
		const bool secondAttack = damageboxHits(*second, firstBounds);

		const bool firstHit = firstAttack && first->onHit(*second);
		if (!second->isAlive())
			return;

		const bool secondHit = secondAttack && second->onHit(*first);
		if (firstHit || secondHit || !firstBounds.findIntersection(secondBounds))
			return;

		// Only enemies deal contact damage. Inactive attack frames allow contact.
		if (second->collisionGroup == Group::Enemy)
			second->onHit(*first, false);
		else if (first->collisionGroup == Group::Enemy)
			first->onHit(*second, false);
	}

	// Platforms only block nodes whose feet were above them in the last tick.
	bool passesThroughPlatform(const SceneNode& node, const SceneNode& platform)
	{
		if (platform.collisionGroup != SceneNode::CollisionGroup::Platform || node.getCollisionTypeWith(platform) != SceneNode::CollisionType::Block)
			return false;

		const sf::FloatRect lastBounds = node.getLastCollisionBounds();
		return lastBounds.position.y + lastBounds.size.y > platform.getLastCollisionBounds().position.y;
	}

	// Calls onCollision for both of the colliding nodes, with the side of each node that was hit and the amount it is pushed by.
	void notifyCollision(SceneNode& a, SceneNode& b)
	{
		if (a.getCollisionTypeWith(b) == SceneNode::CollisionType::NoCollision)
			return;

		if (passesThroughPlatform(a, b) || passesThroughPlatform(b, a))
			return;

		std::optional info = findCollisionInfo(a, b);
		if (!info)
			return;

		CollisionSide sideA = info->side;
		CollisionSide sideB;

		if (sideA == CollisionSide::Left || sideA == CollisionSide::Right)
			sideB = (sideA == CollisionSide::Left) ? CollisionSide::Right : CollisionSide::Left;
		else
			sideB = (sideA == CollisionSide::Top) ? CollisionSide::Bottom : CollisionSide::Top;

		auto isStatic = [](const SceneNode& node) {
			return node.collisionGroup == SceneNode::CollisionGroup::WorldStatic || node.collisionGroup == SceneNode::CollisionGroup::Platform;
		};

		// Static nodes ignore the push, so the other node is pushed by the full amount.
		if (isStatic(a) || isStatic(b))
		{
			a.onCollision(b, sideA, info->push);
			b.onCollision(a, sideB, info->push);
		}
		// The push is distributed inversely proportional to the weights.
		else
		{
			const float totalWeight = a.weight + b.weight;
			const float pushA = info->push * (b.weight / totalWeight);
			const float pushB = info->push * (a.weight / totalWeight);

			a.onCollision(b, sideA, pushA);
			b.onCollision(a, sideB, pushB);
		}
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

const std::vector<TempUpgrade::Data>& Room::getPlayerTempUpgrades() const
{
	return mPlayer->getTempUpgrades();
}

const std::vector<PermUpgrade::Data>& Room::getPlayerPermUpgrades() const
{
	return mPlayer->getPermUpgrades();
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

bool Room::isBossAlive() const
{
	return mBoss->isAlive();
}

bool Room::hasBossEnteredView() const
{
	return mBoss && mBoss->enteredView;
}

void Room::checkBossEnteredView(const sf::FloatRect& viewBounds)
{
	if (mBoss && mBoss->getCollisionBounds().findIntersection(viewBounds))
		mBoss->enteredView = true;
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
	spawnUpgrades();
	checkProjectiles();
	removeDeadEnemies();
	removeCollectedUpgrades();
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

	// Room sprite nodes
	for (auto& spriteNode : data.spriteNodes)
	{
		mSpriteNodes.push_back(spriteNode.get());
		mSceneLayers[Platforms]->attachChild(std::move(spriteNode));
	}

	// Player
	auto player = std::make_unique<::Player>(mTextureManager.get(TextureID::Player));
	player->setPosition(mPlayerSpawn);
	player->setScale(PLAYER_SCALE);
	mPlayer = player.get();
	mPlayer->invincible = false;
	mPlayer->drawHitbox = false;
	mPlayer->drawDamagebox = false;
	mPlayer->addUpgrade(PermUpgrade::Data());
	mEntities.push_back(player.get());
	mSceneLayers[Player]->attachChild(std::move(player));

	// Test enemies

	auto testEnemy = std::make_unique<Knight>(mTextureManager.get(TextureID::Knight), mPlayer);
	testEnemy->setPosition({ 750.f, 0.f });
	testEnemy->setScale(ROOM1_SCALE);
	// mEntities.push_back(testEnemy.get());
	// mSceneLayers[Objects]->attachChild(std::move(testEnemy));

	auto testEnemy1 = std::make_unique<Knight>(mTextureManager.get(TextureID::Knight), mPlayer);
	testEnemy1->setPosition({ 400.f, 0.f });
	testEnemy1->setScale(ROOM1_SCALE);
	// mEntities.push_back(testEnemy1.get());
	// mSceneLayers[Objects]->attachChild(std::move(testEnemy1));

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
	testWizard->setPosition({ 500.f, 0.f });
	testWizard->setScale(ROOM1_SCALE);
	// mEntities.push_back(testWizard.get());
	// mSceneLayers[Objects]->attachChild(std::move(testWizard));

	ProjectileData robotBullet{
		&mTextureManager.get(TextureID::RobotBullet),
		ROBOT_BULLET_HITBOX,
		ROBOT_BULLET_FRAME_SIZE,
		ROBOT_BULLET_SCALE,
	};

	auto testRobot = std::make_unique<Robot>(mTextureManager.get(TextureID::Robot), mPlayer, robotBullet);
	testRobot->setPosition({ 620.f, -32.f });
	testRobot->setScale(ROBOT_SCALE);
	// mEntities.push_back(testRobot.get());
	// mSceneLayers[Objects]->attachChild(std::move(testRobot));

	auto testRobot1 = std::make_unique<Robot>(mTextureManager.get(TextureID::Robot), mPlayer, robotBullet);
	testRobot1->setPosition({ 820.f, -32.f });
	testRobot1->setScale(ROBOT_SCALE);
	// mEntities.push_back(testRobot1.get());
	// mSceneLayers[Objects]->attachChild(std::move(testRobot1));

	// The boss's jump points are BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE inside the left and right room walls.
	auto testBossRobot = std::make_unique<BossRobot>(mTextureManager.get(TextureID::BossRobot), mTextureManager.get(TextureID::DeathRayStart), mTextureManager.get(TextureID::DeathRay), mPlayer,
		std::make_pair(mRoomBounds.position.x + BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE, mRoomBounds.position.x + mRoomBounds.size.x - BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE), robotBullet);
	testBossRobot->setPosition({ 1220.f, -32.f });
	testBossRobot->setScale(BOSS_ROBOT_SCALE);
	mEntities.push_back(testBossRobot.get());
	mSceneLayers[Objects]->attachChild(std::move(testBossRobot));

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
	platform->setPosition({ 400.f, -260.f });
	platform->setScale({ 30.f, 1.f });
	mSpriteNodes.push_back(platform.get());
	mSceneLayers[Platforms]->attachChild(std::move(platform));

	auto spikes = std::make_unique<SpriteNode>(mTextureManager.get(TextureID::Spikes), SceneNode::CollisionGroup::KillZone);
	spikes->setPosition({ 700.f, -48.f });
	spikes->setScale({ 3.f, 3.f });
	// mSpriteNodes.push_back(spikes.get());
	// mSceneLayers[Platforms]->attachChild(std::move(spikes));

	// Only enemies registered in the scene can be the room's boss.
	for (Entity* entity : mEntities)
	{
		auto* boss = dynamic_cast<Boss*>(entity);
		if (!boss)
			continue;

		assert(mBoss == nullptr && "A room can have at most one boss.");

		mBoss = boss;
	}

	// Walls and platforms stay in the scene for the lifetime of this room.
	mFloors.reserve(mBoundaryWalls.size() + mSpriteNodes.size());

	for (const SceneNode::Ptr& wall : mBoundaryWalls)
		mFloors.push_back(wall.get());

	for (SpriteNode* spriteNode : mSpriteNodes)
		mFloors.push_back(spriteNode);
}

void Room::checkCollisions()
{
	// Every pair is checked with fresh bounds (inside notifyCollision), because onCollision can move the nodes.
	for (std::size_t i = 0; i < mEntities.size(); ++i)
	{
		Entity& entity = *mEntities[i];
		auto* pawn = dynamic_cast<Pawn*>(&entity);

		// Room bounds
		for (const SceneNode::Ptr& wall : mBoundaryWalls)
			notifyCollision(*wall, entity);

		// Room sprite nodes
		for (SpriteNode* spriteNode : mSpriteNodes)
			notifyCollision(*spriteNode, entity);

		// Other entities
		for (std::size_t j = i + 1; j < mEntities.size(); ++j)
		{
			Entity& other = *mEntities[j];
			if (pawn)
			{
				if (auto* otherPawn = dynamic_cast<Pawn*>(&other))
					checkPawnHits(*pawn, *otherPawn);
			}
			notifyCollision(entity, other);
		}
	}

	// Update grounded states after all collisions have been resolved.
	for (Entity* entity : mEntities)
	{
		entity->updateGrounded(mFloors);

		if (auto* enemy = dynamic_cast<Enemy*>(entity))
			enemy->updateLedgeAhead(mFloors);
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

		for (SpriteNode* spriteNode : mSpriteNodes)
		{
			if (projectile->isMarkedForRemoval())
				break;
			notifyCollision(*spriteNode, *projectile);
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

void Room::spawnUpgrades()
{
	std::vector<std::unique_ptr<Upgrade>> newUpgrades;

	// Spawn upgrades for every enemy that just died with a 50% chance.
	for (Entity* entity : mEntities)
	{
		auto* enemy = dynamic_cast<Enemy*>(entity);
		if (enemy && !enemy->isBoss() && enemy->didJustDie() && randomInt(0, 1) == 1)
		{
			auto upgrade = std::make_unique<Upgrade>(mTextureManager, TempUpgrade::Data(), "Upgrade");
			upgrade->setPosition(enemy->getWorldCenter());
			upgrade->velocity = enemy->velocity;
			upgrade->setScale({ 4.f, 4.f });
			newUpgrades.push_back(std::move(upgrade));
		}
	}

	// Add the new upgrades to the entity list and scene graph.
	for (auto& upgrade : newUpgrades)
	{
		if (!upgrade)
			continue;

		mEntities.push_back(upgrade.get());
		mSceneLayers[Upgrades]->attachChild(std::move(upgrade));
	}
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

void Room::removeCollectedUpgrades()
{
	auto removed = std::remove_if(mEntities.begin(), mEntities.end(),
		[this](Entity* entity)
		{
			auto* upgrade = dynamic_cast<Upgrade*>(entity);
			if (!upgrade || !upgrade->isMarkedForRemoval())
				return false;

			mSceneLayers[Upgrades]->detachChild(*upgrade);
			return true;
		});
	mEntities.erase(removed, mEntities.end());
}
