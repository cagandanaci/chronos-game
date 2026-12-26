#pragma once

#include "ResourceManager.h"
#include "SpriteNode.h"
#include "Pawn.h"
#include "Player.h"
#include "Enemy.h"

#include <array>
#include <memory>
#include <vector>

#include <SFML/Graphics.hpp>

// TODO(Bedirhan): Hit detection in Room.cpp works, but a few things need changing:
// - checkPawnHits decides who hits whom with dynamic_cast and Entity::PawnType, and assumes the pair is
//   exactly one Player and one Enemy. Use the collision groups (getCollisionTypeWith) instead, so it
//   still works when new pawn types are added.
// - damageboxHits checks the damage frames, but Pawn::onHit already checks them. Remove it from damageboxHits.
//
// What I changed in it:
// - actionState is protected now, so it uses getActionState().
// - Removed the isAnimationFinished check, Attacking already ends when the animation finishes.
// - Contact damage has its own onHit call now, with isDamageboxHit set to false.
// - An enemy killed by the player's hit can't hit back in the same frame.

// NEW: Rooms are now decided to have one background texture, whose bottom-left corner will be always positioned at 0,0.
// And the four walls surrounding it won't be inside the room bounds.
// For reference, the top-left corner of the floor should also be at 0,0.

// Room 1 background texture is repeated now. Scale its bounds size horizontally by a factor of four to make the room larger.
// Add two platforms to experiment with jumping.

/*
*===============================================================
*						ROOM DATA STRUCT
*===============================================================
*/

// Everything a room needs to build itself. It can't be copied because of the unique_ptrs, use std::move.
struct RoomData
{
	// Bounds of the room in world coordinates. The room's background is stretched to fit these bounds.
	sf::FloatRect bounds;

	// Collidable platforms of the room. The room takes the ownership of them while building its scene.
	std::vector<std::unique_ptr<SpriteNode>> platforms;

	// The position where the player spawns in the room.
	sf::Vector2f playerSpawn;
};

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
	Room(sf::RenderWindow& window, const TextureManager& textureManager, RoomData data);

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
		LayerCount
	};

	// Sets the room's bounds and spawn point, creates the layers and attaches the scene nodes to them using the room data.
	void buildScene(RoomData& data);

	// Checks the collisions of the entities with the room bounds, the platforms and other entities,
	// and calls onCollision for every colliding node. It must be called after the update.
	void checkCollisions();

	void collectProjectiles();
	void checkProjectiles();

	// Removes the enemies marked for removal. It must be called after all the collision checks.
	void removeDeadEnemies();

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	sf::RenderWindow& mWindow;
	const TextureManager& mTextureManager;

	sf::FloatRect mRoomBounds;
	sf::Vector2f mPlayerSpawn;

	// The room bounds as four invisible walls just outside of the room. They aren't in the scene graph,
	// they exist so that the bounds can be passed to onCollision like any other scene node.
	std::vector<SceneNode::Ptr> mBoundaryWalls;

	SceneNode mSceneGraph;								// Root of the scene graph.
	std::array<SceneNode*, LayerCount> mSceneLayers{};	// Non-owning pointers to the layers, the scene graph owns them.

	// Non-owning pointers for checking collisions, the scene graph owns the nodes.
	std::vector<Entity*> mEntities;
	std::vector<Projectile*> mProjectiles;
	std::vector<SpriteNode*> mPlatforms;

	// The player. Written as ::Player because the Layer enum also has a Player value.
	::Player* mPlayer = nullptr;
	// The enemy with a boss health bar. 
	Enemy* mBoss = nullptr;	
};