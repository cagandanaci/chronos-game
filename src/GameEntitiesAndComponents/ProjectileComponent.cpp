#include "ProjectileComponent.h"
#include "Pawn.h"
#include "SceneNode.h"

#include <memory>
#include <utility>

ProjectileComponent::ProjectileComponent(
	const Pawn& owner,
	ProjectileData data)
	: speed(data.speed)
	, damage(data.damage)
	, cooldownDuration(data.fireCooldown)
	, mOwner(owner)
	, mTexture(data.texture)
	, mScale(data.scale)
	, mFrameSize(data.frameSize)
	, mHitbox(data.hitbox)
	, mFlyClip(data.flyClip)
{
}

void ProjectileComponent::update(sf::Time dt)
{
	if (mCooldownTimer > sf::Time::Zero)
	{
		mCooldownTimer -= (dt < mCooldownTimer) ? dt : mCooldownTimer;
	}
}

bool ProjectileComponent::canFire() const
{
	return mTexture && mCooldownTimer <= sf::Time::Zero;
}

void ProjectileComponent::fire(sf::Vector2f spawnOffset)
{
	if (!canFire())
		return;

	float dir = mOwner.getFacingDirection();

	auto projectile = std::make_unique<Projectile>(
		*mTexture,
		mFrameSize,
		mHitbox,
		mFlyClip,
		mOwner.getType(),
		dir,
		speed,
		damage
	);

	// Use owner's world position because projectiles live in their own scene layer
	sf::Vector2f spawnPos = mOwner.getWorldPosition() + sf::Vector2f(spawnOffset.x * dir, spawnOffset.y);
	projectile->setPosition(spawnPos);
	projectile->setScale(mScale);

	mCurrentProjectile = std::move(projectile);
	mCooldownTimer = cooldownDuration;
}

Projectile::Ptr ProjectileComponent::takeCurrentProjectile()
{
	return std::move(mCurrentProjectile);
}
