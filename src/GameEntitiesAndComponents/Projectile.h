#pragma once

#include "Entity.h"
#include "Constants.h"

/*
*===============================================================
*					PROJECTILE CLASS
*===============================================================
*/

class Projectile : public Entity
{
public:
	enum class AnimID
	{
		Fly
	};

	enum class OwnerType
	{
		Player,
		Enemy
	};

	Projectile(
		const sf::Texture& texture,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		const AnimationClip& flyClip,
		OwnerType ownerType,
		float direction,
		float speed = DEFAULT_PROJECTILE_SPEED,
		float damage = 10.f,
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
	float mDamage = 10.f;
	bool mMarkedForRemoval = false;
};
