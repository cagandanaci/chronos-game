#pragma once

#include "Entity.h"
#include "Constants.h"
#include "ResourceManager.h"

#include <memory>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					PROJECTILE CLASS
*===============================================================
*/

// Represents a fired projectile moving horizontally through the world.
// Handles collision detection, damage delivery, optional impact animation, and self-removal.
class Projectile : public Entity
{
public:
	// Identifies which type of pawn fired the projectile (e.g., Player or Enemy).
	using OwnerType = Entity::PawnType;

	// Smart pointer alias for owning Projectile instances in the scene graph.
	using Ptr = std::unique_ptr<Projectile>;

	// Animation clip identifiers for the projectile's lifecycle.
	enum class AnimID
	{
		Fly,		// Played continuously while traveling.
		Collision	// Played once on impact before removal.
	};

	// Constructs a projectile with its texture, hitbox, owner type, travel direction, speed, damage, and animation clips.
	Projectile(
		const sf::Texture& texture,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		OwnerType ownerType,
		float direction,
		float speed = DEFAULT_PROJECTILE_SPEED,
		float damage = DEFAULT_PROJECTILE_DAMAGE,
		const AnimationClip& flyClip = DEFAULT_PROJECTILE_FLY_CLIP,
		const AnimationClip& collisionClip = DEFAULT_PROJECTILE_COLLISION_CLIP,
		const std::string& name = "projectile"
	);

	virtual ~Projectile() = default;

	// Handles collisions with walls, pawns, or other nodes; applies damage and triggers the collision animation or marks for removal.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	// Returns true when the projectile has finished colliding/animating and is ready to be removed from the scene graph.
	bool isMarkedForRemoval() const;

	// Returns the base damage dealt by this projectile on hit.
	float getDamage() const;

	// Returns the PawnType that fired this projectile.
	OwnerType getOwnerType() const;

	// The volley the projectile belongs to. Set by the ProjectileComponent that fires it.
	unsigned int getVolleyID() const;

	// Assigns the volley ID used to group projectiles fired in the same attack clip.
	void setVolleyID(unsigned int volleyID);

	// Returns the projectile's velocity. Change the speed to change how fast it flies.
	sf::Vector2f getVelocity() const;

private:
	// Keeps the velocity in line with the speed and the facing direction.
	virtual void updateCurrent(sf::Time dt) override;

	// Updates the active animation clip (Fly or Collision) and marks for removal when the collision clip finishes.
	virtual void updateAnimations() override;

	// Hides the velocity inherited from Entity when accessed through a Projectile. Only the speed is meant to be changed.
	using Entity::velocity;

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

public:
	// Projectile's speed on horizontal axis.
	float speed = DEFAULT_PROJECTILE_SPEED;

	// One of them is played when the projectile hits something. Set by the ProjectileComponent that fires it.
	std::vector<SoundID> hitSounds;

private:
	// The type of pawn that fired this projectile.
	OwnerType mOwnerType;
	// Base damage dealt when hitting a valid target.
	float mDamage = DEFAULT_PROJECTILE_DAMAGE;
	// Shared ID for all projectiles fired in the same volley. 0 if unassigned.
	unsigned int mVolleyID = 0;

	// True if a collision animation clip was provided and should be played on impact.
	bool mHasCollisionAnimation = false;
	// True once the projectile has hit a valid target or obstacle.
	bool mCollided = false;
	// True when the projectile is ready to be detached and destroyed by the scene graph.
	bool mMarkedForRemoval = false;
};
