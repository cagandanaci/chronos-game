#pragma once

#include "Entity.h"
#include "Constants.h"

#include <memory>
#include <string>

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
		Fly
	};

	Projectile(
		const sf::Texture& texture,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		const AnimationClip& flyClip,
		OwnerType ownerType,
		float direction,
		float speed = DEFAULT_PROJECTILE_SPEED,
		float damage = DEFAULT_PROJECTILE_DAMAGE,
		const std::string& name = "projectile"
	);

	virtual ~Projectile() = default;

	virtual void onCollision(const SceneNode& other, CollisionSide side) override;

	bool isMarkedForRemoval() const;

	float getDamage() const;
	OwnerType getOwnerType() const;

private:
	virtual void updateAnimations() override;

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	OwnerType mOwnerType;
	float mSpeed = DEFAULT_PROJECTILE_SPEED;
	float mDamage = DEFAULT_PROJECTILE_DAMAGE;
	bool mMarkedForRemoval = false;
};
