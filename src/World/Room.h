#pragma once

#include "ResourceManager.h"
#include "SpriteNode.h"
#include "Pawn.h"

// TODO(Bedirhan): Either create a Level class that contains a set of rooms, and let World own it. This Level would
// be responsible for doing the transitions from one room to the other. 
//
// Or give that responsibility to the World directly. Giving it to levels allows adding more functionality
// like increasing difficulty by layer etc. but the design choice is up to you.
//
// Player pointer will be stored as a unique_ptr in World during transitions. 
// 
// Rooms should be stored in a container regardless as there can be more than one.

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

	// World will call this function to set camera to the player's position.
	sf::Vector2f getPlayerCenter() const;

	const sf::FloatRect& getBounds() const;
	sf::Vector2f getPlayerSpawn() const;

	void processEvents(const std::optional<sf::Event> event);
	void update(sf::Time dt);
	void draw();

private:
	enum Layer
	{
		Background,
		Platforms,
		Objects,
		Projectiles,
		LayerCount
	};

	// Sets the room's bounds and spawn point, creates the layers and attaches the scene nodes to them using the room data.
	void buildScene(RoomData& data);

	// Checks the collisions of the entities with the room bounds, the platforms and other entities,
	// and calls onCollision for every colliding node. It must be called after the update.
	void checkCollisions();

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
	std::vector<SpriteNode*> mPlatforms;

	// Temporary: only for testing, the player will replace this.
	TestEntity* mTestEntity = nullptr;
};