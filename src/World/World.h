#pragma once

#include "ResourceManager.h"
#include "Room.h"

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						WORLD CLASS
*===============================================================
*/

class World
{
public:
	explicit World(sf::RenderWindow& window, const TextureManager& textureManager);

	// Deleted copy constructors.
	World(const World&) = delete;
	World& operator=(const World&) = delete;

	void processEvents(const sf::Event& event);
	void update(sf::Time dt);
	void render();

private:


	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/


	sf::RenderWindow& mWindow;
	sf::View mWorldView;					// Camera
	const TextureManager& mTextureManager;

	// Temporary: a single room until Level is implemented, then Level will own the rooms.
	// World will need access to the current room being played, when Levels are implemented.
	Room mRoom;

	// Player pointer will be added here; it will hold the player during room transitions.
};