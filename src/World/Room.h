#pragma once

#include "ResourceManager.h"
#include "SpriteNode.h"
#include "Pawn.h"
#include "Player.h"
#include "Enemy.h"
#include "Boss.h"

#include <array>
#include <memory>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						ROOM DATA STRUCT
*===============================================================
*/

// Everything a room needs to build itself. It can't be copied because of the unique_ptrs, use std::move.
struct RoomData
{
	enum class ID
	{
		Room1x1,
		Room1x2,
		Room2x1,
		Room2x2,
	};

	// ID of the room.
	ID id;

	// Bounds of the room in world coordinates. The room's background is stretched to fit these bounds.
	sf::FloatRect bounds;
	TextureID background = TextureID::Room1Background;
	sf::IntRect backgroundRect;
	TextureID floor = TextureID::Room1Floor;
	TextureID leftWall = TextureID::Room1LeftWall;
	TextureID rightWall = TextureID::Room1RightWall;
	sf::Vector2f teleporterPosition;
	bool lastInLevel = false;

	// The scene graph takes ownership of these nodes when the room is built.
	std::vector<std::unique_ptr<SpriteNode>> spriteNodes;

	// The position where the player spawns in the room.
	sf::Vector2f playerSpawn;

	// Enemy spawn data for this room.
	std::vector<EnemyData> enemies;
};

using RoomID = RoomData::ID;

/*
*===============================================================
*						ROOM CLASS
*===============================================================
*/

// A room stores the root of the scene graph and the layers that its scene nodes are attached to.
// Rooms build their own scenes in buildScene() by creating layers and attaching scene nodes to them.
// The room doesn't own the resources, the texture manager must outlive it.
//
// Rooms only detect the collisions, they don't resolve them. When two nodes collide, onCollision is called for both of them
// with the side that was hit, and the nodes handle the rest in their own onCollision functions.

class Room
{
public:
	Room(sf::RenderWindow& window, const TextureManager& textureManager, RoomData data,
		std::unique_ptr<::Player> player = nullptr);

	bool readyToLeave() const;
	bool isLastInLevel() const { return mLastInLevel; }
	std::unique_ptr<::Player> releasePlayer();
	void grantUpgradeSlot() { ++mPlayer->permanentUpgradeSlots; }

	// Deleted copy constructors.
	Room(const Room&) = delete;
	Room& operator=(const Room&) = delete;

	// Returns the players health. Returns 0 if player is dead.
	// Returns PLAYER_MAX_HEALTH if mPlayer is nullptr.
	float getPlayerHealth() const;
	// Returns the player's max health. Returns PLAYER_MAX_HEALTH if mPlayer is nullptr.
	float getPlayerMaxHealth() const;
	// Returns the heal count of the player.
	int getPlayerHealCount() const;
	// Return the upgrades that the player holds.
	const std::vector<TempUpgrade::Data>& getPlayerTempUpgrades() const;
	const std::vector<PermUpgrade::Data>& getPlayerPermUpgrades() const;
	unsigned int getPlayerPermUpgradeSlots() const;
	// Returns true while the player's health is above zero. Also true if there is no player.
	bool isPlayerAlive() const;
	// Returns true once the player is dead and its death animation has finished.
	bool isPlayerDeathFinished() const;

	// Returns true if the room has a boss, even if the boss is dead.
	bool hasBoss() const;
	// Returns the bosses health. Returns -1 if boss is dead, which can be used to remove the boss health bar.
	// Returns -1 if there is mBoss is nullptr.
	float getBossHealth() const;
	// Returns the boss's max health, even if the boss is dead. Returns -1 if mBoss is nullptr.
	float getBossMaxHealth() const;
	// Returns true while the boss' health is above zero.
	bool isBossAlive() const;
	// Returns true once the boss has entered the view, even if it left the view or died afterwards.
	bool hasBossEnteredView() const;
	// World calls this every tick with the area that the camera sees.
	void checkBossEnteredView(const sf::FloatRect& viewBounds);

	// Returns true once every enemy in the room is dead.
	bool isCleared() const;

	// World will call this function to set camera to the player's position.
	sf::Vector2f getPlayerCenter() const;

	const sf::FloatRect& getBounds() const;
	sf::Vector2f getPlayerSpawn() const;

	void processEvents(const sf::Event& event);
	void update(sf::Time dt);
	void draw();

private:
	enum Layer
	{
		Background,
		Platforms,
		Objects,
		Player,
		Projectiles,
		Teleportation,
		Upgrades,
		LayerCount
	};

	// Sets the room's bounds and spawn point, creates the layers and attaches the scene nodes to them using the room data.
	void buildScene(RoomData& data, std::unique_ptr<::Player> player);
	void updateExit();
	void spawnTeleporter();
	void spawnEnemy(const EnemyData& data, const std::string& name);

	// Checks the collisions of the entities with the room bounds, the platforms and other entities,
	// and calls onCollision for every colliding node. It must be called after the update.
	void checkCollisions();

	void collectProjectiles();
	void checkProjectiles();

	// Checks every entity, when an enemy dies it spawns a temporary upgrade.
	// Permanent rewards and teleporters are handled in updateExit().
	void spawnUpgrades();

	// Removes the enemies marked for removal. It must be called after all the collision checks.
	void removeDeadEnemies();

	// Removes the upgrades marked for removal. It must be called after all the collision checks.
	void removeCollectedUpgrades();

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	RoomID mID;

	sf::RenderWindow& mWindow;
	const TextureManager& mTextureManager;

	sf::FloatRect mRoomBounds;
	sf::Vector2f mPlayerSpawn;
	sf::Vector2f mExitPosition;
	bool mLastInLevel = false;
	bool mRewardSpawned = false;
	bool mTeleporting = false;
	AnimatedSpriteNode* mTeleporter = nullptr;
	enum class ExitAnimation { Idle, Teleportation };

	// The room bounds as four invisible walls just outside of the room. They aren't in the scene graph,
	// they exist so that the bounds can be passed to onCollision like any other scene node.
	std::vector<SceneNode::Ptr> mBoundaryWalls;

	SceneNode mSceneGraph;								// Root of the scene graph.
	std::array<SceneNode*, LayerCount> mSceneLayers{};	// Non-owning pointers to the layers, the scene graph owns them.

	// Non-owning pointers for checking collisions, the scene graph owns the nodes.
	std::vector<Entity*> mEntities;
	std::vector<Projectile*> mProjectiles;
	std::vector<SpriteNode*> mSpriteNodes;
	std::vector<SceneNode*> mFloors; // Non-owning pointers to boundary walls and platforms.

	// The player. Written as ::Player because the Layer enum also has a Player value.
	::Player* mPlayer = nullptr;
	// The enemy with a boss health bar. 
	Boss* mBoss = nullptr;
};