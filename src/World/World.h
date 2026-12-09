#pragma once

#include "ResourceManager.h"
#include "Room.h"

/*
*===============================================================
*						WORLD CLASS
*===============================================================
*/

// TODO (Bedirhan) : Create the composition hierarchy between world◆-level◆-room.	

// Levels should store every room the player will enter.

// Rooms will store the root of the scene graph, like World does in the book's example.
// The layer system will also be in the room.

// Rooms will also build scenes in their buildScene functions by creating layers,
// attaching child scene nodes to their parents, and providing access to the
// necessary resources for every scene node. The book has an example of the buildScene 
// function as well.

// Rooms will also be responsible for checking collision. Use onCollision for all scene nodes 
// whem they collide with a collidable node.

// Be aware that when building scenes, the mGrounded is currently initialized as true for 
// all entities. Make sure that is true for every entity initialized.

// Load resources in Application.cpp and use the resource manager to access them if you want.


class World
{
public:
	explicit World(sf::RenderWindow& window, const TextureManager& textureManager);

	// Deleted copy constructors.
	World(const World&) = delete;
	World& operator=(const World&) = delete;

	void processEvents(const std::optional<sf::Event> event);
	void update(sf::Time dt);
	void render();

private:


	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/


	sf::RenderWindow& mWindow;
	sf::View mWorldView;					// Camera
	const TextureManager& mTextureManager;
	sf::FloatRect mWorldBounds;

	// Temporary: a single room until Level is implemented, then Level will own the rooms.
	Room mRoom;

	// Player pointer will be added here; it will hold the player during room transitions.
};