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

class Projectile : public Entity
{
public:
	using OwnerType = Entity::PawnType;

	using Ptr = std::unique_ptr<Projectile>;

	enum class AnimID
	{
		Fly,
		Collision
	};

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

	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	bool isMarkedForRemoval() const;

	float getDamage() const;
	OwnerType getOwnerType() const;

	// The volley the projectile belongs to. Set by the ProjectileComponent that fires it.
	unsigned int getVolleyID() const;
	void setVolleyID(unsigned int volleyID);

	// Returns the projectile's velocity. Change the speed to change how fast it flies.
	sf::Vector2f getVelocity() const;

private:
	// Keeps the velocity in line with the speed and the facing direction.
	virtual void updateCurrent(sf::Time dt) override;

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
	OwnerType mOwnerType;
	float mDamage = DEFAULT_PROJECTILE_DAMAGE;
	unsigned int mVolleyID = 0;
	
	bool mHasCollisionAnimation = false;
	bool mCollided = false;
	bool mMarkedForRemoval = false;
};
