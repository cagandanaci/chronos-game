#pragma once

#include "Projectile.h"
#include "Constants.h"
#include "ResourceManager.h"

#include <vector>

#include <SFML/Graphics.hpp>

class Pawn;
class SceneNode;

/*
*===============================================================
*					PROJECTILE DATA STRUCT
*===============================================================
*/

// Holds the configuration used to spawn a Projectile (texture, physics, animations, and sounds).
// Default constructed data (ProjectileData{}) has no texture, so the pawn can't fire.
struct ProjectileData
{
	// Initializes projectile properties with default fallback values from Constants.h.
	ProjectileData(
		const sf::Texture* texture = nullptr,
		std::vector<SoundID> attackSounds = {},
		std::vector<SoundID> hitSounds = {},
		sf::FloatRect hitbox = { {},{} },
		sf::Vector2i frameSize = DEFAULT_PROJECTILE_FRAME_SIZE,
		sf::Vector2f scale = DEFAULT_PROJECTILE_SCALE,
		float speed = DEFAULT_PROJECTILE_SPEED,
		float damage = DEFAULT_PROJECTILE_DAMAGE,
		AnimationClip flyClip = DEFAULT_PROJECTILE_FLY_CLIP,
		AnimationClip collideClip = DEFAULT_PROJECTILE_COLLISION_CLIP
	) : texture(texture), attackSounds(attackSounds), hitSounds(hitSounds), hitbox(hitbox), frameSize(frameSize), scale(scale), speed(speed), damage(damage), flyClip(flyClip), collideClip(collideClip)
	{
	}

	// Sprite sheet texture for the projectile. Nullptr disables firing.
	const sf::Texture* texture = nullptr;
	// Collision hitbox of the projectile in its frame pixels.
	sf::FloatRect hitbox;
	// Size of a single frame on the projectile sprite sheet, in pixels.
	sf::Vector2i frameSize = DEFAULT_PROJECTILE_FRAME_SIZE;
	// World scale applied to the projectile sprite and hitbox.
	sf::Vector2f scale = DEFAULT_PROJECTILE_SCALE;
	// Horizontal travel speed of the projectile in pixels per second.
	float speed = DEFAULT_PROJECTILE_SPEED;
	// Base damage dealt when the projectile hits a valid target.
	float damage = DEFAULT_PROJECTILE_DAMAGE;
	// Looping animation clip played while the projectile is flying.
	AnimationClip flyClip = DEFAULT_PROJECTILE_FLY_CLIP;
	// Non-looping animation clip played upon collision before the projectile is destroyed.
	AnimationClip collideClip = DEFAULT_PROJECTILE_COLLISION_CLIP;

	// One of them is played when the projectile is fired. Silent if empty.
	std::vector<SoundID> attackSounds;
	// One of them is played when the projectile hits something. Silent if empty.
	std::vector<SoundID> hitSounds;
};

/*
*===============================================================
*				PROJECTILE COMPONENT CLASS
*===============================================================
*/

// Manages projectile creation for an owning Pawn.
// Newly spawned projectiles are temporarily stored here until the scene graph retrieves them.
class ProjectileComponent
{
public:
	// Constructs the component bound to its owner Pawn and initial projectile configuration.
	ProjectileComponent(
		const Pawn& owner,
		ProjectileData data
	);

	// Returns false if there is no projectile texture. The fire cooldown is the pawn's (Pawn::canFire).
	bool canFire() const;

	// Creates a Projectile at the owner's world position and stores it in mCurrentProjectile.
	// spawnOffset is in the owner's frame pixels, given for a right-facing owner. It is scaled with the owner.
	void fire(sf::Vector2f spawnOffset = DEFAULT_PROJECTILE_OFFSET);

	// Moves the pointer to the projectile fired in the game tick. Returns nullptr if no projectile was fired.
	Projectile::Ptr takeCurrentProjectile();

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
public:
	// The data every fired projectile is made from. Changes affect the projectiles fired after them.
	ProjectileData data;

private:
	// Reference to the Pawn that owns this component and fires the projectiles.
	const Pawn& mOwner;
	// Holds the most recently fired projectile until it is taken by the world/scene graph.
	Projectile::Ptr mCurrentProjectile;
};
