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

void Projectile::onCollision(const SceneNode& other, CollisionSide side)
{
	Entity::onCollision(other, side);

	// Ignore non-physical trigger zones and other projectiles
	if (other.collisionGroup == CollisionGroup::DetectionZone ||
		other.collisionGroup == CollisionGroup::Projectile ||
		other.collisionGroup == CollisionGroup::DefaultNode ||
		other.collisionGroup == CollisionGroup::Animation)
	{
		return;
	}

	// Ignore collision with pawns of the same faction as the shooter
	if (const auto* pawn = dynamic_cast<const Pawn*>(&other))
	{
		bool sameFaction =
			(mOwnerType == OwnerType::Player && pawn->getType() == Pawn::Type::Player) ||
			(mOwnerType == OwnerType::Enemy && pawn->getType() == Pawn::Type::Enemy);

		if (sameFaction)
			return;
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
