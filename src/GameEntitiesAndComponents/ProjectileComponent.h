#pragma once

#include "AnimationComponent.h"
#include "Projectile.h"

class Pawn;
class SceneNode;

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
		const sf::Texture& projectileTexture,
		sf::Vector2i frameSize,
		const AnimationClip& flyClip,
		float projectileSpeed = DEFAULT_PROJECTILE_SPEED,
		float projectileDamage = 10.f,
		sf::Time fireCooldown = sf::seconds(0.3f)
	);

	void update(sf::Time dt);

	bool canFire() const;

	Projectile* fire(SceneNode& targetLayer, sf::Vector2f spawnOffset = sf::Vector2f(0.f, 0.f));

	void setProjectileSpeed(float speed);
	float getProjectileSpeed() const;

	void setProjectileDamage(float damage);
	float getProjectileDamage() const;

	void setFireCooldown(sf::Time cooldown);
	sf::Time getFireCooldown() const;

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	const Pawn& mOwner;
	const sf::Texture& mTexture;
	sf::Vector2i mFrameSize;
	AnimationClip mFlyClip;

	float mSpeed;
	float mDamage;
	sf::Time mCooldown;
	sf::Time mCooldownTimer = sf::Time::Zero;
};