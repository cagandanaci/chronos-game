#pragma once

#include "ResourceManager.h"
#include "SpriteNode.h"
#include "Pawn.h"

// TODO(Bedirhan): Add a function that detects collisions with the room bounds and other scene nodes.
// Call onCollision for every colliding object, making sure to give the collision side argument correctly 
// (check onCollision's description). All collision handling will be done in onCollision by me.
// 
// Collision check should be after update.
// 
// Create a RoomData struct. Ask for one in Room's constructor. Use the data in it in buildScene.
// This struct would store the room's bounds, platforms (as collidable sprite nodes) and spawn point for the player.
//
// Give each room its own mRoomBounds value. Set it in buildScene with the given data.
// 
// Either create a Level class that contains a set of rooms, and let World own it. This Level would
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
*						ROOM CLASS
*===============================================================
*/

// A room stores the root of the scene graph and the layers that its scene nodes are attached to.
// Rooms build their own scenes in buildScene() by creating layers and attaching scene nodes to them.
// The room doesn't own the resources, the texture manager must outlive it.

class Room
{
public:
	Room(sf::RenderWindow& window, const TextureManager& textureManager);

	// Deleted copy constructors.
	Room(const Room&) = delete;
	Room& operator=(const Room&) = delete;

	// World will call this function to set camera to the player's position.
	sf::Vector2f getPlayerCenter();  

	void processEvents(const std::optional<sf::Event> event);
	void update(sf::Time dt);
	void draw();

private:
	enum Layer
	{
		Background,
		Objects,
		Projectiles,
		LayerCount
	};

	// Creates the layers and attaches the scene nodes to them.
	void buildScene();

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	sf::RenderWindow& mWindow;
	const TextureManager& mTextureManager;

	SceneNode mSceneGraph;								// Root of the scene graph.
	std::array<SceneNode*, LayerCount> mSceneLayers{};	// Non-owning pointers to the layers, the scene graph owns them.

	// Temporary: only for testing, the player will replace this.
	TestEntity* mTestEntity = nullptr;
	// Temporary
	SpriteNode* mTestFloor = nullptr;
	SpriteNode* mTestWall1 = nullptr;
	SpriteNode* mTestWall2 = nullptr;
};
