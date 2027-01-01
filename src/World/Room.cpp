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

		auto isEnemy = [](const Pawn& pawn) {
			return pawn.collisionGroup == Group::Enemy || pawn.collisionGroup == Group::Boss;
		};

		// Only enemies deal contact damage. Inactive attack frames allow contact.
		if (isEnemy(*second))
			second->onHit(*first, false);
		else if (isEnemy(*first))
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

Room::Room( sf::RenderWindow& window, const TextureManager& textureManager, RoomData data, std::unique_ptr<::Player> player)
	: mID(data.id), 
	mWindow(window),
	mTextureManager(textureManager)
{
	buildScene(data, std::move(player));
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

unsigned int Room::getPlayerPermUpgradeSlots() const
{
	return mPlayer->permanentUpgradeSlots;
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
	return mBoss && mBoss->isAlive();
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

void Room::buildScene(RoomData& data, std::unique_ptr<::Player> player)
{
	// Room bounds and spawn point
	mRoomBounds = data.bounds;
	mPlayerSpawn = data.playerSpawn;
	mExitPosition = data.teleporterPosition;
	mLastInLevel = data.lastInLevel;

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

	auto background = std::make_unique<SpriteNode>(mTextureManager.get(data.background), data.backgroundRect);
	const sf::Vector2f backgroundScale{ 2.f, 2.f };
	background->setPosition(mRoomBounds.position);
	background->setScale(backgroundScale);
	mSceneLayers[Background]->attachChild(std::move(background));

	// The floor and the walls are only visuals just outside of the room bounds, the boundary walls handle the collision.
	const sf::Texture& floorTexture = mTextureManager.get(data.floor);
	const sf::Texture& leftWallTexture = mTextureManager.get(data.leftWall);
	const sf::Texture& rightWallTexture = mTextureManager.get(data.rightWall);

	const int leftWallWidth = static_cast<int>(leftWallTexture.getSize().x);
	const int rightWallWidth = static_cast<int>(rightWallTexture.getSize().x);
	const int floorHeight = static_cast<int>(floorTexture.getSize().y);

	auto addBorder = [&](const sf::Texture& texture, const sf::IntRect& textureRect, sf::Vector2f borderPosition)
		{
			auto border = std::make_unique<SpriteNode>(texture, textureRect);
			border->setPosition(borderPosition);
			border->setScale(backgroundScale);
			mSceneLayers[Background]->attachChild(std::move(border));
		};

	addBorder(leftWallTexture, { { 0, 0 }, { leftWallWidth, data.backgroundRect.size.y } }, { position.x - leftWallWidth * backgroundScale.x, position.y });
	addBorder(rightWallTexture, { { 0, 0 }, { rightWallWidth, data.backgroundRect.size.y } }, { position.x + size.x, position.y });
	// The floor also continues under the walls. The texture is repeated.
	addBorder(floorTexture, { { -leftWallWidth, 0 }, { leftWallWidth + data.backgroundRect.size.x + rightWallWidth, floorHeight } },
		{ position.x - leftWallWidth * backgroundScale.x, position.y + size.y });

	// Room sprite nodes
	for (auto& spriteNode : data.spriteNodes)
	{
		mSpriteNodes.push_back(spriteNode.get());
		mSceneLayers[Platforms]->attachChild(std::move(spriteNode));
	}

	// Keep the same player (health and permanent upgrades) across rooms. The heals are refilled and the temporary upgrades are removed.
	if (!player)
	{
		player = std::make_unique<::Player>(mTextureManager.get(TextureID::Player));
		player->setScale(PLAYER_SCALE);
		player->invincible = false;
		player->drawHitbox = false;
		player->drawDamagebox = false;
	}
	player->setPosition(mPlayerSpawn);
	player->setHealth(player->maxHealth);
	player->healCount = PLAYER_MAX_HEALS;
	player->clearTempUpgrades();
	player->velocity = {};
	player->acceleration = {};
	player->properties.physicsEnabled = true;
	player->invisible = false;
	mPlayer = player.get();
	mEntities.push_back(mPlayer);
	mSceneLayers[Player]->attachChild(std::move(player));

	for (std::size_t i = 0; i < data.enemies.size(); ++i)
		spawnEnemy(data.enemies[i], "enemy" + std::to_string(i + 1));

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
		if (spriteNode->collisionGroup == SceneNode::CollisionGroup::Platform)
			mFloors.push_back(spriteNode);
	mPlayer->updateGrounded(mFloors);
}

void Room::processEvents(const sf::Event& event)
{
}

void Room::update(sf::Time dt)
{
	// Begin Play for the nodes that haven't begun play before.
	mSceneGraph.beginPlay();

	if (mTeleporting)
	{
		// Keep the player in the portal while the two animations run.
		mPlayer->update(dt);
		mTeleporter->update(dt);

		// The permanent upgrades keep animating. Collisions aren't checked while teleporting, so they would fall through the floor with physics.
		for (Entity* entity : mEntities)
		{
			auto* upgrade = dynamic_cast<Upgrade*>(entity);
			if (!upgrade || upgrade->permData.type == PermUpgrade::Type::Null)
				continue;

			upgrade->properties.physicsEnabled = false;
			upgrade->update(dt);
		}
		removeCollectedUpgrades();
		return;
	}

	mSceneGraph.update(dt);

	collectProjectiles();
	checkCollisions();
	spawnUpgrades();
	checkProjectiles();
	removeDeadEnemies();
	removeCollectedUpgrades();
	updateExit();
}

void Room::draw()
{
	mWindow.draw(mSceneGraph);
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

	// Every enemy that just died has a chance to spawn an upgrade.
	for (Entity* entity : mEntities)
	{
		auto* enemy = dynamic_cast<Enemy*>(entity);
		if (enemy && !enemy->isBoss() && enemy->didJustDie() && randomInt(1, 100) <= TEMP_UPGRADE_SPAWN_CHANCE)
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

void Room::spawnEnemy(const EnemyData& data, const std::string& name)
{
	std::unique_ptr<Enemy> enemy;
	switch (data.type)
	{
	case EnemyType::Knight:
		enemy = std::make_unique<Knight>(mTextureManager.get(TextureID::Knight), mPlayer, name);
		break;
	case EnemyType::Minotaur:
		enemy = std::make_unique<Minotaur>(mTextureManager.get(TextureID::Minotaur), mPlayer, name);
		break;
	case EnemyType::Wizard:
		enemy = std::make_unique<Wizard>(mTextureManager.get(TextureID::Wizard), mPlayer, data.projectileData, name);
		break;
	case EnemyType::Robot:
		enemy = std::make_unique<Robot>(mTextureManager.get(TextureID::Robot), mPlayer, data.projectileData, name);
		break;
	case EnemyType::BossRobot:
		enemy = std::make_unique<BossRobot>(mTextureManager.get(TextureID::BossRobot),
			mTextureManager.get(TextureID::DeathRayStart), mTextureManager.get(TextureID::DeathRay), mPlayer,
			std::make_pair(mRoomBounds.position.x + BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE,
				mRoomBounds.position.x + mRoomBounds.size.x - BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE),
			data.projectileData, name);
		break;
	}
	enemy->setPosition(data.position);
	enemy->setScale(data.scale);
	mEntities.push_back(enemy.get());
	mSceneLayers[Objects]->attachChild(std::move(enemy));
}

bool Room::isCleared() const
{
	for (const auto* entity : mEntities)
	{
		const auto* enemy = dynamic_cast<const Enemy*>(entity);
		if (enemy && enemy->isAlive())
			return false;
	}

	return true;
}

void Room::updateExit()
{
	if (!mPlayer->isAlive())
		return;

	if (!mTeleporter)
	{
		if (!isCleared())
			return;

		const auto held = mPlayer->getPermUpgrades().size();
		if (mLastInLevel && held < static_cast<std::size_t>(PermUpgrade::Type::Null))
		{
			if (!mRewardSpawned)
			{
				auto reward = std::make_unique<Upgrade>(mTextureManager, mPlayer, "Permanent upgrade");
				reward->setScale({ 4.f, 4.f });
				reward->setPosition({ mExitPosition.x - 50.f, mExitPosition.y });
				mEntities.push_back(reward.get());
				mSceneLayers[Upgrades]->attachChild(std::move(reward));
				mRewardSpawned = true;
				if (held < mPlayer->permanentUpgradeSlots)
					return;
			}
			else
			{
				// A collected reward can still be playing its removal animation.
				for (auto* entity : mEntities)
				{
					const auto* upgrade = dynamic_cast<const Upgrade*>(entity);
					if (upgrade && upgrade->permData.type != PermUpgrade::Type::Null && !upgrade->isCollected())
						return;
				}
			}
		}
		spawnTeleporter();
	}

	if (!mPlayer->getCollisionBounds().findIntersection(mTeleporter->getCollisionBounds()))
		return;

	mTeleporting = true;
	mPlayer->properties.physicsEnabled = false;
	mTeleporter->animationComp.play(ExitAnimation::Teleportation);
	mPlayer->disappear(mTeleporter->animationComp.getCurrentClipDuration());
}

void Room::spawnTeleporter()
{
	auto portal = std::make_unique<AnimatedSpriteNode>(mTextureManager.get(TextureID::Teleporter),
		sf::Vector2i{ 64, 64 }, SceneNode::CollisionGroup::DetectionZone, "teleporter");
	portal->setPosition(mExitPosition);
	portal->setScale({ 3.f, 3.f });
	portal->setHitbox(TELEPORTER_HITBOX);
	portal->animationComp.addClip(ExitAnimation::Idle, AnimationClip(0, 4, sf::seconds(0.1f)), true);
	portal->animationComp.addClip(ExitAnimation::Teleportation, AnimationClip(1, 18, sf::seconds(0.1f), false));
	mTeleporter = portal.get();
	mSceneLayers[Teleportation]->attachChild(std::move(portal));
}

bool Room::readyToLeave() const
{
	return mTeleporting && mPlayer && mPlayer->invisible;
}

std::unique_ptr<::Player> Room::releasePlayer()
{
	assert(readyToLeave());
	auto node = mSceneLayers[Player]->detachChild(*mPlayer);
	mEntities.erase(std::remove(mEntities.begin(), mEntities.end(), mPlayer), mEntities.end());
	mPlayer = nullptr;
	return std::unique_ptr<::Player>(static_cast<::Player*>(node.release()));
}
