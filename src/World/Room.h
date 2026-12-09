#pragma once

#include "ResourceManager.h"
#include "SpriteNode.h"
#include "Entity.h"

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

	void processEvents(const std::optional<sf::Event> event);
	void update(sf::Time dt);
	void draw();

private:
	enum Layer
	{
		Background,
		Objects,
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
};
