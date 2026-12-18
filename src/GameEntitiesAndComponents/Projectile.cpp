#include "Projectile.h"
#include "Pawn.h"

Projectile::Projectile(
	const sf::Texture& texture,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	const AnimationClip& flyClip,
	OwnerType ownerType,
	float direction,
	float speed,
	float damage,
	const std::string& name)
	: Entity(texture, frameSize, hitbox, name)
	, mOwnerType(ownerType)
	, mSpeed(speed)
	, mDamage(damage)
{
	collisionGroup = CollisionGroup::Projectile;

	properties.gravityEnabled = false;
	properties.runningEnabled = false;
	properties.groundDeceleration = 0.f;
	properties.airDeceleration = 0.f;
	properties.maxMovementSpeed = mSpeed;

	setFacingDirection(direction);
	float normalizedDir = getFacingDirection();

	acceleration = sf::Vector2f(0.f, 0.f);
	velocity = sf::Vector2f(normalizedDir * mSpeed, 0.f);

	addAnimationClip(AnimID::Fly, flyClip, true);
}

void Projectile::onCollision(SceneNode& other, CollisionSide side)
{
	Entity::onCollision(other, side);

	// Ignore collision with pawns of the same faction as the shooter
	if (auto* pawn = dynamic_cast<Pawn*>(&other))
	{
		bool sameFaction = (mOwnerType == pawn->getType());

		if (sameFaction)
			return;

		pawn->takeDamage(mDamage, *this);
	}

	mMarkedForRemoval = true;
}

bool Projectile::isMarkedForRemoval() const
{
	return mMarkedForRemoval;
}

float Projectile::getDamage() const
{
	return mDamage;
}

Projectile::OwnerType Projectile::getOwnerType() const
{
	return mOwnerType;
}

void Projectile::updateAnimations()
{
	playAnimation(AnimID::Fly);
}
