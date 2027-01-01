#include "World.h"
#include "GameSave.h"
#include "SoundPlayer.h"
#include "Constants.h"

#include <memory>
#include <utility>

// TODO(Bedirhan): addEnemy assumes that all enemies have a 3x3 scale. Fix that.
//
// NEW: We don't care about which levels are cleared, but about which rooms are cleared.
// You can tell whether a level is cleared by checking if its last room is cleared.
// 
// NEW: The new GameSave object reference needs access to the ID of the current room and every
// room cleared at least once. Create accessors for both.
// 
// Make sure the system that builds scenes follows the principles of generic coding and code
// reusability.
// 
// Create Room 3 and Room 4 according to the notes.
//
// MOVEMENT SOUNDS: The movement sound of an entity changes according to:
//	1. Floor material (stone, concrete)
//	2. Method of movement (walking for most, rolling for the robots)
//
// Think of an ideal way to play a sound according to these two factors.
// After doing so, implement it in the code. You can edit whichever file you want: World, Room,
// Pawn etc.
//
// Implement the level system. You can create a level class as we originally considered, or use
// something else if you decide it's more fitting. The last room of a level always gives a reward,
// which is a permanent upgrade, and permanently increases the number of permanent upgrade slots
// if it was the first time the player finished that room.
//
// In the future, we might create a UI that allows the player to choose one of multiple options for
// a permanent upgrade, so consider building the system accordingly.
//
// Rooms 1 and 2 are Level 1, Rooms 3 and 4 are Level 2.
//
// If you find yourself needing something related to UI, like the creation of a State or GUI components,
// let me know. Do not create things like Level Over screens without using the State System.
//
// Dying starts the player from Level 1 Room 1. Permanent upgrades and slots are kept. The player doesn't
// get a new slot for finishing a room that was already finished in that playthrough. (Dying doesn't end
// a playthrough.) I will add a playthrough data system this weekend.
//
// When the player spawns in a room, they will start invisible and then appear using the appear function, with
// a teleporter animation playing in reverse. That reverse play function will be created by Moustafa
// by this weekend.

namespace
{
	ProjectileData wizardFireball(const TextureManager& mTextureManager)
	{
		return {
			&mTextureManager.get(TextureID::Fireball),
			{ SoundID::FireballShoot },
			{ SoundID::FireballHit },
			WIZARD_FIREBALL_HITBOX,
			WIZARD_FIREBALL_FRAME_SIZE,
			WIZARD_FIREBALL_SCALE,
			WIZARD_FIREBALL_SPEED,
			WIZARD_FIREBALL_DAMAGE,
			AnimationClip(0, WIZARD_FIREBALL_FLY_FRAME_COUNT, WIZARD_FIREBALL_FLY_FRAME_DURATION),
			AnimationClip(0, WIZARD_FIREBALL_COLLIDE_FRAME_COUNT, WIZARD_FIREBALL_COLLIDE_FRAME_DURATION, false)
		};
	}

	ProjectileData robotBullet (const TextureManager& mTextureManager)
	{
		return {
			&mTextureManager.get(TextureID::RobotBullet),
			{ SoundID::FireballShoot },
			{ },
			ROBOT_BULLET_HITBOX,
			ROBOT_BULLET_FRAME_SIZE,
			ROBOT_BULLET_SCALE
		};
	}

	void addEnemy(RoomData& room, const TextureManager& textures, EnemyType type, sf::Vector2f position)
	{
		EnemyData enemy;
		enemy.type = type;
		enemy.position = position;
		enemy.scale = { 3.f, 3.f };
		if (type == EnemyType::Wizard)
			enemy.projectileData = wizardFireball(textures);
		if (type == EnemyType::Robot || type == EnemyType::BossRobot)
			enemy.projectileData = robotBullet(textures);
		room.enemies.push_back(std::move(enemy));
	}

	RoomData makeRoom1(const TextureManager& textures)
	{
		RoomData data;
		data.id = RoomID::Room1x1;
		data.background = TextureID::Room1Background;
		data.floor = TextureID::Room1Floor;
		data.leftWall = TextureID::Room1LeftWall;
		data.rightWall = TextureID::Room1RightWall;
		data.backgroundRect = { { 0, 0 },{ 2880, 596 } };
		data.bounds = { { 0.f, -1192.f },{ 5760.f, 1192.f } };
		data.playerSpawn = { 176.f, 0.f };
		data.teleporterPosition = { 5392.f, -165.f };

		const sf::Vector2f platforms[] = {
			{ 2208.f, -320.f },{ 2016.f, -320.f },{ 1824.f, -320.f },{ 1632.f, -320.f },
			{ 736.f, -224.f },{ 2560.f, -416.f },{ 2848.f, -512.f },{ 3104.f, -672.f },
			{ 4544.f, -672.f },{ 4352.f, -672.f },{ 4160.f, -672.f },{ 3968.f, -672.f },
			{ 352.f, -128.f },{ 1184.f, -320.f },{ 3776.f, -480.f },{ 3648.f, -480.f },
			{ 3456.f, -480.f },{ 3328.f, -480.f }
		};
		int index = 0;
		for (auto position : platforms)
		{
			auto platform = std::make_unique<SpriteNode>(textures.get(TextureID::RoomPlatform),
				sf::IntRect({ 0, 0 }, { 64, 7 }), SceneNode::CollisionGroup::Platform,
				"platform" + std::to_string(++index));
			platform->setPosition(position);
			platform->setScale({ 4.f, 4.f });
			data.spriteNodes.push_back(std::move(platform));
		}

		index = 0;
		for (float x : { 3328.f, 3424.f, 3520.f, 3616.f, 3712.f, 3808.f, 3904.f, 3936.f })
		{
			auto trap = std::make_unique<SpriteNode>(textures.get(TextureID::Spikes),
				SceneNode::CollisionGroup::KillZone, "trap" + std::to_string(++index));
			trap->setPosition({ x, -528.f });
			trap->setScale({ 3.f, 3.f });
			data.spriteNodes.push_back(std::move(trap));
		}

		addEnemy(data, textures, EnemyType::Knight, { 1392.f, 0.f });
		addEnemy(data, textures, EnemyType::Wizard, { 2352.f, -320.f });
		addEnemy(data, textures, EnemyType::Knight, { 2864.f, 0.f });
		addEnemy(data, textures, EnemyType::Minotaur, { 4688.f, -672.f });
		addEnemy(data, textures, EnemyType::Minotaur, { 4336.f, 0.f });
		addEnemy(data, textures, EnemyType::Wizard, { 4752.f, 0.f });
		return data;
	}

	RoomData makeRoom2(const TextureManager& textures)
	{
		RoomData data;
		data.id = RoomID::Room1x1;
		data.background = TextureID::Room2Background;
		data.floor = TextureID::Room2Floor;
		data.leftWall = TextureID::Room2LeftWall;
		data.rightWall = TextureID::Room2RightWall;
		data.backgroundRect = { { 0, 0 },{ 1980, 300 } };
		data.bounds = { { 0.f, -600.f },{ 3960.f, 600.f } };
		data.playerSpawn = { 112.f, 0.f };
		data.teleporterPosition = { 3696.f, -176.f };
		data.lastInLevel = true;

		addEnemy(data, textures, EnemyType::Knight, { 1104.f, 0.f });
		addEnemy(data, textures, EnemyType::Wizard, { 1648.f, 0.f });
		addEnemy(data, textures, EnemyType::Minotaur, { 2352.f, 0.f });
		addEnemy(data, textures, EnemyType::Wizard, { 3056.f, 0.f });
		return data;
	}

}

World::World(sf::RenderWindow& window, const TextureManager& textureManager, GameSave& gameSave)
	: mWindow(window),
	mWorldView(window.getDefaultView()),
	mTextureManager(textureManager),
	mRoom(std::make_unique<Room>(window, textureManager, makeRoom1(textureManager))),
	mGameSave(gameSave)
{
	mWorldView.zoom(2.f);
	updateView();
}

void World::processEvents(const sf::Event& event)
{
	mRoom->processEvents(event);
}

void World::update(sf::Time dt)
{
	if (mLevelComplete)
		return;

	SoundPlayer::setListenerPosition(mRoom->getPlayerCenter());
	mRoom->update(dt);
	if (mRoom->readyToLeave())
	{
		if (mRoom->isLastInLevel())
		{
			// Only the first clear of this level in this run grants a slot.
			if (mClearedLevels.insert(mLevelNumber).second)
				mRoom->grantUpgradeSlot();
			mLevelComplete = true;
			return;
		}

		auto player = mRoom->releasePlayer();
		mRoom = std::make_unique<Room>(mWindow, mTextureManager, makeRoom2(mTextureManager), std::move(player));
	}

	updateView();
	mRoom->checkBossEnteredView({ mWorldView.getCenter() - mWorldView.getSize() / 2.f, mWorldView.getSize() });

	mGameSave.update(this);
}

void World::render()
{
	mWindow.setView(mWorldView);
	mRoom->draw();
}

void World::updateView()
{
	sf::Vector2f viewCenter = mRoom->getPlayerCenter() + sf::Vector2f(0.f, -300.f);
	mWorldView.setCenter(viewCenter);
}

bool World::isRoomCleared() const
{
	return mRoom->isCleared();
}

float World::getPlayerHealth() const
{
	return mRoom->getPlayerHealth();
}

float World::getPlayerMaxHealth() const
{
	return mRoom->getPlayerMaxHealth();
}

int World::getPlayerHealCount() const
{
	return mRoom->getPlayerHealCount();
}

const std::vector<TempUpgrade::Data>& World::getPlayerTempUpgrades() const
{
	return mRoom->getPlayerTempUpgrades();
}

const std::vector<PermUpgrade::Data>& World::getPlayerPermUpgrades() const
{
	return mRoom->getPlayerPermUpgrades();
}

unsigned int World::getPlayerPermUpgradeSlots() const
{
	return mRoom->getPlayerPermUpgradeSlots();
}

bool World::isPlayerAlive() const
{
	return mRoom->isPlayerAlive();
}

bool World::isPlayerDeathFinished() const
{
	return mRoom->isPlayerDeathFinished();
}

bool World::hasBoss() const
{
	return mRoom->hasBoss();
}

float World::getBossHealth() const
{
	return mRoom->getBossHealth();
}

float World::getBossMaxHealth() const
{
	return mRoom->getBossMaxHealth();
}

bool World::isBossAlive() const
{
	return mRoom->isBossAlive();
}

bool World::hasBossEnteredView() const
{
	return mRoom->hasBossEnteredView();
}
