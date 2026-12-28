#pragma once

#include "Entity.h"
#include "Random.h"
#include "ResourceManager.h"

/*
*===============================================================
*						UPGRADE CLASS
*===============================================================
*/

// Upgrade data is stored in the upgrade entity until player collides with the upgrade entity; 
// where at that point, the data is transferred to the player.

// Upgrades that are removed from the player when their duration is over.
namespace TempUpgrade
{
	// Null must be the last one at all times.
	enum class Type
	{
		IncreaseDamage,		// x2 damage
		IncreaseHeal,		// x1.2 heal
		IncreaseSpeed,		// x1.5 speed
		IncreaseResistance, // x1.5 resistance
		Null
	};

	// Returns how long the upgrade lasts.
	sf::Time getDuration(Type type);

	// The type is random by default.
	struct Data
	{
		Type type = randomEnum(0, Type::Null);
		sf::Time duration = getDuration(type);
		sf::Time timer = sf::Time::Zero;
	};

	// Returns the name that is shown to the player.
	std::string getName(Type type);
	// Returns the color of the orb and the name.
	sf::Color getColor(Type type);
}

// Upgrades that the player keeps.
namespace PermUpgrade
{
	// Null must be the last one at all times.
	enum class Type
	{
		HealersWill, // Increase Max Health By 50.
		ShieldOfAtlas,  // Increase Resistance By 1.
		LaserSword,	  // Increase Damage to all attacks by 10.
		Null
	};

	// The type is random by default.
	struct Data
	{
		Type type = randomEnum(0, Type::Null);
	};

	TextureID getTextureID(Type type);
	// Returns the part of the texture that is shown in the GUI.
	sf::IntRect getIconRect(Type type);
}

class Player;

class Upgrade : public Entity
{
public:
	// The texture, the frame size, the hitbox and the animations are chosen from the type of the upgrade.
	Upgrade(
		const TextureManager& textureManager,
		TempUpgrade::Data data,
		const std::string& name = DEFAULT_STRING.data()
	);
	// The type of a permanent upgrade is chosen randomly from the ones that the player doesn't have.
	// The player must not have all of them.
	Upgrade(
		const TextureManager& textureManager,
		const Player* player,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Upgrade() = default;

	// Gives the upgrade to the player it collides with.
	// Temporary ones are marked for removal immediately, permanent ones after their removal animation.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	bool isMarkedForRemoval() const;
	bool isCollected() const { return mCollected; }

	// The type of the one that isn't used is Null.
	const TempUpgrade::Data tempData;
	const PermUpgrade::Data permData;

private:
	enum class AnimID
	{
		Initial,
		Idle,
		Removal
	};

	Upgrade(
		const TextureManager& textureManager,
		PermUpgrade::Data data,
		const std::string& name
	);

	virtual void updateAnimations() override;

	bool mCollected = false;
	bool mMarkedForRemoval = false;
};
