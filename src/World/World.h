#pragma once

#include "AnimationComponent.h"
#include "ResourceManager.h"
#include "SceneNode.h"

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
// attaching child scene nodes to their parents, and providing access to the necessary resources for every scene node.
// The book has an example of the buildScene function as well.

// Load resources in Application.cpp and use the resource manager to access them.


class World
{
public:
	explicit World(sf::RenderWindow& window, const TextureManager& textureManager);

	// Deleted copy constructors.
	World(const World&) = delete;
	World& operator=(const World&) = delete;

	// For health bar test.
	const int& getTempSpriteHealth() const { return mTempSprite.getHealth(); }
	int getTempSpriteMaxHealth() const { return mTempSprite.getMaxHealth(); }

	void processEvents(const std::optional<sf::Event> event);
	void update(sf::Time dt);
	void render();

private:
	enum Layer
	{
		Background,
		Objects,
		LayerCount
	};

	enum class PlayerAnim
	{
		Idle,
		Running,
		Attack1
	};

	enum class SecondTestAnim
	{
		Slide,
		Attack3,
		Died
	};

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	sf::RenderWindow& mWindow;
	sf::View mWorldView;					// Camera
	const TextureManager& mTextureManager;

	sf::Sprite mBackground;

	/*
		Temporary struct with a sprite and an animation component for testing.
	*/
	template <typename AnimEnum>
	struct TempSprite
	{
		TempSprite(const sf::Texture& texture, sf::Vector2i frameSize)
			: mSprite(texture)
			, mAnimComp(frameSize)
		{
		}

		sf::Sprite mSprite;
		AnimationComponent<AnimEnum> mAnimComp;
		int health = 100;
		const int maxHealth = 100;

		const int& getHealth() const { return health; }
		int getMaxHealth() const { return maxHealth; }

		void processEvents(const std::optional<sf::Event> event)
		{
			if (!event)
				return;

			if (const auto keyReleased = event->getIf<sf::Event::KeyReleased>())
			{
				switch (keyReleased->scancode)
				{
					case sf::Keyboard::Scan::NumpadPlus:
						health = (health + 10 > maxHealth) ? maxHealth : (health + 10);
						break;
					case sf::Keyboard::Scan::NumpadMinus:
						health = health > 10 ? health - 10 : 0;
						break;
				}
			}
		}

		void update(sf::Time dt)
		{
			mSprite.setTextureRect(mAnimComp.update(dt));
		}
	};

	TempSprite<PlayerAnim> mTempSprite;
	TempSprite<SecondTestAnim> mTempSprite2;

	// Player pointer will be added here, it will hold player during room transitions.
};