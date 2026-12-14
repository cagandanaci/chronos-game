#pragma once

#include "Entity.h"
#include "Constants.h"

class Pawn;

// TODO(Moustafa): Make the projectile store the type of the owner, as an enum class or something 
// else you can choose, not the whole owner as the projectile can outlive its owner, which would 
// leave mOwner dangling. Sorry if it wasn't clear in the last TODO.
// 
// NEW : Set projectile's collision group to Projectile. 
// 
// NEW : Entities now have a separate hitbox. Adapt it to projectile. It is already added as a
// parameter in Projectile's constructor. It isn't added in ProjectileComponent.
// 
// Don't let mMarkedForRemoval be modified outside of the projectile. They are only going 
// to get marked for removal on collision, so only onCollision should do so.
//
// In ProjectileComponent.h, remove the redundant getters and setters of speed, damage and 
// cooldown and make them public instead. For public variables, the convention we are using
// is without the "m". 
// e.g.: Private "mSpeed" becomes public "speed".
// 
// ProjectileComponent should use the world position for the spawn point in fire() function, 
// not the owner's relative position, because we will probably let projectiles have their own layer.
//
// Projectile component can hold its owner as a pointer, or a reference as it can't be null,
// because it can't outlive its owner.
// 
// Give the animation clip parameter in ProjectileComponent's constructor a default value with only
// one frame.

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

	Projectile(
		const sf::Texture& texture,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		const AnimationClip& flyClip,
		const Pawn* owner,
		float damage = DEFAULT_PROJECTILE_DAMAGE,
		float speed = DEFAULT_PROJECTILE_SPEED,
		const std::string& name = "defaultProjectile"
	);

	virtual ~Projectile() = default;

	virtual void onCollision(const SceneNode& other, CollisionSide side) override;

	bool isMarkedForRemoval() const;

	void markForRemoval();

	float getDamage() const;
	const Pawn* getOwner() const;

private:
	virtual void updateAnimations() override;

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	const Pawn* mOwner;
	float mSpeed = DEFAULT_PROJECTILE_SPEED;
	float mDamage = 10.f;
	bool mMarkedForRemoval = false;
};