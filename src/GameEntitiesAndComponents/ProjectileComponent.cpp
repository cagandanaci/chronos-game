#include "ProjectileComponent.h"
#include "Pawn.h"
#include "SceneNode.h"

#include <cmath>
#include <memory>
#include <utility>

ProjectileComponent::ProjectileComponent(
	const Pawn& owner,
	ProjectileData data)
	: data(data)
	, mOwner(owner)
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
	return data.texture && mCooldownTimer <= sf::Time::Zero;
}

void ProjectileComponent::fire(sf::Vector2f spawnOffset)
{
	if (!canFire())
		return;

	float dir = mOwner.getFacingDirection();

	auto projectile = std::make_unique<Projectile>(
		*data.texture,
		data.frameSize,
		data.hitbox,
		mOwner.getType(),
		dir,
		data.speed,
		data.damage,
		data.flyClip,
		data.collideClip
	);

	// The offset is in the owner's frame pixels, so it is scaled with the owner.
	const sf::Vector2f ownerScale = mOwner.getScale();
	const sf::Vector2f scaledOffset(spawnOffset.x * std::abs(ownerScale.x) * dir, spawnOffset.y * std::abs(ownerScale.y));

	// Use owner's world position because projectiles live in their own scene layer
	sf::Vector2f spawnPos = mOwner.getWorldPosition() + scaledOffset;
	projectile->setPosition(spawnPos);
	projectile->setScale(data.scale);

	mCurrentProjectile = std::move(projectile);
	mCooldownTimer = data.fireCooldown;
}

Projectile::Ptr ProjectileComponent::takeCurrentProjectile()
{
	return std::move(mCurrentProjectile);
}
