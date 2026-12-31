#pragma once

#include "Projectile.h"
#include "Constants.h"
#include "ResourceManager.h"

#include <vector>

#include <SFML/Graphics.hpp>

class Pawn;
class SceneNode;

// Default constructed data (ProjectileData{}) has no texture, so the pawn can't fire.
struct ProjectileData
{
	ProjectileData(
		const sf::Texture* texture = nullptr,
		std::vector<SoundID> attackSounds = {},
		std::vector<SoundID> hitSounds = {},
		sf::FloatRect hitbox = { {}, {} },
		sf::Vector2i frameSize = DEFAULT_PROJECTILE_FRAME_SIZE,
		sf::Vector2f scale = DEFAULT_PROJECTILE_SCALE,
		float speed = DEFAULT_PROJECTILE_SPEED,
		float damage = DEFAULT_PROJECTILE_DAMAGE,
		AnimationClip flyClip = DEFAULT_PROJECTILE_FLY_CLIP,
		AnimationClip collideClip = DEFAULT_PROJECTILE_COLLISION_CLIP
	) : texture(texture), attackSounds(attackSounds), hitSounds(hitSounds), hitbox(hitbox), frameSize(frameSize), scale(scale), speed(speed), damage(damage), flyClip(flyClip), collideClip(collideClip)
	{}

	const sf::Texture* texture = nullptr;
	sf::FloatRect hitbox;
	sf::Vector2i frameSize = DEFAULT_PROJECTILE_FRAME_SIZE;
	sf::Vector2f scale = DEFAULT_PROJECTILE_SCALE;
	float speed = DEFAULT_PROJECTILE_SPEED;
	float damage = DEFAULT_PROJECTILE_DAMAGE;
	AnimationClip flyClip = DEFAULT_PROJECTILE_FLY_CLIP;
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

class ProjectileComponent
{
public:
	ProjectileComponent(
		const Pawn& owner,
		ProjectileData data
	);

	// Returns false if there is no projectile texture. The fire cooldown is the pawn's (Pawn::canFire).
	bool canFire() const;

	// Creates a Projectile at the owner's world position.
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
	const Pawn& mOwner;
	Projectile::Ptr mCurrentProjectile;
};
