#include "Projectile.h"
#include "Pawn.h"
#include "SoundPlayer.h"

#include <cassert>

Projectile::Projectile(
	const sf::Texture& texture,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	OwnerType ownerType,
	float direction,
	float speed,
	float damage,
	const AnimationClip& flyClip,
	const AnimationClip& collisionClip,
	const std::string& name)
	: Entity(texture, frameSize, hitbox, name)
	, mOwnerType(ownerType)
	, speed(speed)
	, mDamage(damage)
{
	assert(flyClip.isLooping && "Projectile's fly clip must loop.");
	assert(!collisionClip.isLooping && "Projectile's collision clip must not loop.");

	collisionGroup = (ownerType == OwnerType::Player) ? CollisionGroup::PlayerProjectile : CollisionGroup::EnemyProjectile;

	properties.gravityEnabled = false;
	properties.groundDeceleration = 0.f;
	properties.airDeceleration = 0.f;
	properties.maxMovementSpeed = speed;

	setFacingDirection(direction);
	float normalizedDir = getFacingDirection();

	acceleration = sf::Vector2f(0.f, 0.f);
	velocity = sf::Vector2f(normalizedDir * speed, 0.f);

	addAnimationClip(AnimID::Fly, flyClip, true);
	addAnimationClip(AnimID::Collision, collisionClip, true);

	if (collisionClip.frameCount > 1)
		mHasCollisionAnimation = true;
}

void Projectile::onCollision(SceneNode& other, CollisionSide side, float push)
{
	Entity::onCollision(other, side, push);

	// A projectile that already hit something only plays its collision animation.
	if (mCollided)
		return;

	// Ignore collision with pawns of the same faction as the shooter
	if (auto* pawn = dynamic_cast<Pawn*>(&other))
	{
		bool sameFaction = (mOwnerType == pawn->getType());

		if (sameFaction)
			return;

		// A pawn in hitstun lets projectiles fly through it, unless they are of the volley that hurt it.
		if (pawn->getActionState() == Pawn::ActionState::Hurt && pawn->getHurtVolley() != mVolleyID)
			return;

		pawn->takeDamage(mDamage, *this, {}, hitSounds);
		pawn->setHurtVolley(mVolleyID);
	}
	else
		SoundPlayer::playRandom(hitSounds, getID(), getWorldPosition());

	if (mHasCollisionAnimation)
	{
		mCollided = true;
		mDamage = 0.f;
		velocity = {};
	}
	else
		mMarkedForRemoval = true;
}

sf::Vector2f Projectile::getVelocity() const
{
	return velocity;
}

void Projectile::updateCurrent(sf::Time dt)
{
	// A collided projectile stays where it hit.
	if (!mCollided)
	{
		properties.maxMovementSpeed = speed;
		velocity.x = getFacingDirection() * speed;
	}

	Entity::updateCurrent(dt);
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

unsigned int Projectile::getVolleyID() const
{
	return mVolleyID;
}

void Projectile::setVolleyID(unsigned int volleyID)
{
	mVolleyID = volleyID;
}

void Projectile::updateAnimations()
{
	if (mHasCollisionAnimation && mCollided)
		playAnimation(AnimID::Collision);
	else
		playAnimation(AnimID::Fly);

	if (isAnimationFinished() && mHasCollisionAnimation && mCollided)
		mMarkedForRemoval = true;	
}
