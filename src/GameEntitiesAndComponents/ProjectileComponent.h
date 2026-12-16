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
		sf::FloatRect hitbox,
		const AnimationClip& flyClip = AnimationClip(0, 1, sf::seconds(1.f), false),
		float projectileSpeed = DEFAULT_PROJECTILE_SPEED,
		float projectileDamage = 10.f,
		sf::Time fireCooldown = sf::seconds(0.3f)
	);

	void update(sf::Time dt);

	bool canFire() const;

	// Creates a Projectile at the owner's world position, attaches it to targetLayer,
	// and returns a non-owning pointer to it. Returns nullptr if still on cooldown.
	Projectile* fire(SceneNode& targetLayer, sf::Vector2f spawnOffset = sf::Vector2f(0.f, 0.f));

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
public:
	float speed;
	float damage;
	sf::Time cooldown;

private:
	const Pawn& mOwner;
	const sf::Texture& mTexture;
	sf::Vector2i mFrameSize;
	sf::FloatRect mHitbox;
	AnimationClip mFlyClip;
	sf::Time mCooldownTimer = sf::Time::Zero;
};
