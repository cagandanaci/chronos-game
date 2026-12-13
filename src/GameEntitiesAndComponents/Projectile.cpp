#include "Projectile.h"
#include "Pawn.h"

Projectile::Projectile(
	const sf::Texture& texture,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	const AnimationClip& flyClip,
	const Pawn* owner,
	float damage,
	float speed,
	const std::string& name)
	: Entity(texture, frameSize, hitbox, name)
	, mOwner(owner)
	, mSpeed(speed)
	, mDamage(damage)
{
	assert(owner != nullptr && "Projectile owner cannot be null.");

	properties.gravityEnabled = false;
	properties.runningEnabled = false;
	properties.maxMovementSpeed = mSpeed;

	float direction = mOwner->getFacingDirection();
	setFacingDirection(direction);

	acceleration = sf::Vector2f();
	velocity = sf::Vector2f(direction * mSpeed, 0.f);

	addAnimationClip(AnimID::Fly, flyClip, true);
}

void Projectile::onCollision(const SceneNode& other, CollisionSide side)
{
	Entity::onCollision(other, side);

	if (&other == mOwner)
		return;

	mMarkedForRemoval = true;
}

bool Projectile::isMarkedForRemoval() const
{
	return mMarkedForRemoval;
}

void Projectile::markForRemoval()
{
	mMarkedForRemoval = true;
}

float Projectile::getDamage() const
{
	return mDamage;
}

const Pawn* Projectile::getOwner() const
{
	return mOwner;
}

void Projectile::updateAnimations()
{
	playAnimation(AnimID::Fly);
}